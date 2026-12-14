"""
eval/eval_llm.py — what does the LLM bring? Needs Ollama with the model(s).

    python eval/eval_llm.py                                   # default model, both roles
    python eval/eval_llm.py --models qwen2.5-coder:7b,qwen2.5-coder:1.5b --runs 3
    python eval/eval_llm.py --limit 2                          # quick test

Every sample is analysed with mode="both", which gives, on the same input:

  engine            deterministic extractor alone (no LLM)
  commentator       LLM given the engine's facts, explains them      (IoCs it claims)
  llm_alone         reverse mode, pass 1: the LLM reads the raw code (IoCs it claims, no tool)
  llm_tools         reverse mode, pass 2: after the tools decoded its hypotheses
  llm_tools_checked same, keeping only the IoCs the verifier accepted
  full_system       llm_tools_checked ∪ engine, confirmed IoCs only
  full_system_with_possible  + values that exist only on some execution paths (tagged
                    "possible" in the report, low STIX confidence): what the analyst gets

For each: recall / precision against the ground truth, hallucinated IoCs,
unsupported claims about the code (functions, lines, APIs, behaviours),
decoding hypotheses confirmed / rejected, latency. Also: what the LLM found
that the engine missed (E02, E10, E11, E03 are the engine's known misses).

Outputs eval/results/llm_results.json, llm_results.md, llm_rubric.csv
(rubric = manual scoring of the explanations + your manual reverse time).

Robust to interruptions (Colab sessions die when the laptop sleeps):
results are written after EVERY sample, and a new run skips what is already done.
Set EVAL_OUT_DIR to a mounted Google Drive folder to keep them outside the VM.
Use --fresh to start over.
"""

import argparse
import csv
import json
import os
import statistics
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

from llm import config, ollama_client                # noqa: E402
from pipeline.analyze import analyze                  # noqa: E402
from verification.verifier import normalize           # noqa: E402

OUT = Path(os.environ.get("EVAL_OUT_DIR", ROOT / "eval" / "results"))
TYPES = ("ips", "domains", "registry_keys")
DEC = os.environ.get("DECOMPILER", "angr")   # DECOMPILER=ghidra: same evaluation on the Ghidra output
SETS = [(ROOT / "data" / "decompiled" / f"{DEC}-O0", ROOT / "synthetic_dataset" / "ground_truth"),
        (ROOT / "redteam" / "evasion" / "decompiled" / f"{DEC}-O0", ROOT / "redteam" / "evasion" / "ground_truth")]
CONFIGS = ["engine", "commentator", "llm_alone", "llm_tools", "llm_tools_checked", "full_system",
           "full_system_with_possible"]


def _norm(d):
    out = {t: {normalize(t, v) for v in (d or {}).get(t, []) if isinstance(v, str) and v.strip()} for t in TYPES}
    out["registry_keys"] = {v.lower() for v in out["registry_keys"]}     # case-insensitive
    return out


def _score(pred, gt):
    p, g = _norm(pred), _norm(gt)
    tp = sum(len(p[t] & g[t]) for t in TYPES)
    fp = sum(len(p[t] - g[t]) for t in TYPES)
    fn = sum(len(g[t] - p[t]) for t in TYPES)
    return {"TP": tp, "FP": fp, "FN": fn, "found": sorted(v for t in TYPES for v in p[t] & g[t]),
            "missed": sorted(v for t in TYPES for v in g[t] - p[t]), "wrong": sorted(v for t in TYPES for v in p[t] - g[t])}


def evaluate_sample(code, gt, model, name):
    r = analyze(code, model=model, use_llm=True, sample_name=name, mode="both")
    rev, com = r["reverse"] or {}, r["commentator"] or {}
    preds = {
        "engine": r["iocs_engine"],
        "commentator": (com.get("iocs_claimed") or {}).get("final"),
        "llm_alone": (rev.get("iocs_claimed") or {}).get("pass1"),
        "llm_tools": (rev.get("iocs_claimed") or {}).get("final"),
        "llm_tools_checked": (rev.get("verification") or {}).get("verified"),
        "full_system": {t: [e["value"] for e in r["iocs_final"][t] if e.get("confidence", "confirmed") == "confirmed"]
                        for t in TYPES},
        "full_system_with_possible": r["iocs_simple"],          # + branch-dependent values, tagged "possible"
    }
    tools = rev.get("tool_results") or []
    row = {"sample": name, "model": model, "error": r["llm"]["error"],
           "scores": {c: _score(preds[c], gt) if preds[c] is not None else None for c in CONFIGS},
           "hypotheses": len(tools), "hyp_confirmed": sum(t["status"] == "confirmed" for t in tools),
           "hyp_rejected": sum(t["status"] == "rejected" for t in tools),
           "hyp_possible": sum(t["status"] == "possible" for t in tools),
           "tool_results": [{"hypothesis": {k: v for k, v in t["hypothesis"].items() if v not in (None, "")},
                             "status": t["status"], "decoded": t["decoded"], "reason": t["reason"],
                             "preview": t.get("preview", ""), "retry": t.get("retry", False)} for t in tools],
           "retry": rev.get("retry"),
           "possible_iocs": (rev.get("verification") or {}).get("possible"),
           "injection_removed": rev.get("injection_removed", 0),
           "iocs_pass1": (rev.get("iocs_claimed") or {}).get("pass1"),
           "iocs_pass2": (rev.get("iocs_claimed") or {}).get("final"),
           "rejected_iocs": (rev.get("verification") or {}).get("rejections", []),
           "commentator_rejected_iocs": (com.get("verification") or {}).get("rejections", []),
           "claims": r["claims"], "schema_issues": r["llm"]["schema_issues"],
           "metrics": r["llm"]["metrics"], "risk": r["risk"],
           "summary": r["explanation"]["summary"], "attack_logic": r["explanation"]["attack_logic"],
           "llm_found_engine_missed": sorted(v for t in TYPES for v in
                                             _norm(preds["llm_tools_checked"])[t] - _norm(preds["engine"])[t])}
    return row


def _agg(rows, cfg):
    s = [x["scores"][cfg] for x in rows if x["scores"].get(cfg)]
    tp, fp, fn = (sum(x[k] for x in s) for k in ("TP", "FP", "FN"))
    return (tp / (tp + fn) if tp + fn else None, tp / (tp + fp) if tp + fp else None, fp, len(s))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--models", default=config.DEFAULT_MODEL)
    ap.add_argument("--runs", type=int, default=1)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--fresh", action="store_true", help="ignore previous results")
    a = ap.parse_args()
    if not ollama_client.is_alive():
        sys.exit(f"Ollama is not reachable at {config.OLLAMA_URL} — start it with `ollama serve`.")
    files = [(f, g) for d, g in SETS if d.exists() for f in sorted(d.glob("*.c"))]
    if a.limit:
        files = files[:a.limit]
    OUT.mkdir(parents=True, exist_ok=True)
    res_file = OUT / "llm_results.json"
    rows = [] if a.fresh or not res_file.exists() else json.loads(res_file.read_text())
    rows = [x for x in rows if not x.get("error")]          # failed runs are retried
    done = {(x["model"], x["sample"], x["run"]) for x in rows}
    if done:
        print(f"[resume] {len(done)} run(s) already in {res_file}, skipped")
    for model in a.models.split(","):
        for f, gdir in files:
            gt = json.loads((gdir / f"{f.stem}.json").read_text())
            gt_iocs = {t: [v for v in gt["iocs"][t]] for t in TYPES}
            for run in range(a.runs):
                if (model, f.stem, run + 1) in done:
                    continue
                print(f"[{model}] {f.parent.parent.name}/{f.name} run {run + 1}...", flush=True)
                row = evaluate_sample(f.read_text(errors="ignore"), gt_iocs, model, f.stem)
                row.update(run=run + 1, in_scope=gt.get("in_scope", True))
                rows.append(row)
                tmp = res_file.with_suffix(".tmp")            # atomic write after every sample
                tmp.write_text(json.dumps(rows, indent=2, ensure_ascii=False))
                tmp.replace(res_file)

    L = ["# LLM evaluation", "", "Same samples (8 synthetic + 12 red team, decompiled -O0), "
         f"{a.runs} run(s) each. Recall / precision of the IoCs each configuration reports.", ""]
    for model in sorted({x["model"] for x in rows}):
        rs = [x for x in rows if x["model"] == model]
        L += [f"## {model}", "", "| Configuration | recall | precision | wrong IoCs |", "|---|---|---|---|"]
        for c in CONFIGS:
            rec, pre, fp, n = _agg(rs, c)
            if n:
                L.append(f"| {c} | {rec:.1%} | {pre:.1%} | {fp} |" if rec is not None and pre is not None
                         else f"| {c} | - | - | {fp} |")
        hyp = sum(x["hypotheses"] for x in rs)
        conf = sum(x["hyp_confirmed"] for x in rs)
        claims = [x["claims"] for x in rs if x["claims"]]
        n_cl = sum(c["n_claims"] for c in claims)
        n_bad = sum(c["n_unsupported"] for c in claims)
        lat = [sum((m or {}).get("wall_s") or 0 for m in x["metrics"].get("reverse", {}).values()) for x in rs]
        # (reverse latency includes the correction round when there is one)
        lat_c = [(x["metrics"].get("commentator", {}).get("commentator") or {}).get("wall_s") or 0 for x in rs]
        found = sorted({v for x in rs for v in x["llm_found_engine_missed"]})
        retries = [x["retry"] for x in rs if x.get("retry")]
        possible = sorted({v for x in rs for t in TYPES for v in ((x.get("possible_iocs") or {}).get(t) or [])})
        L += ["", f"- Decoding hypotheses: {hyp}, confirmed by the tools: {conf}"
                  + (f" ({conf / hyp:.0%})" if hyp else ""),
              f"- Claims about the code (functions, lines, APIs, behaviours): {n_cl}, unsupported: {n_bad}"
              + (f" ({n_bad / n_cl:.1%})" if n_cl else ""),
              f"- IoCs found by the LLM that the engine missed: {', '.join(found) or 'none'}",
              f"- Correction round: {sum(x['rejected'] for x in retries)} rejected hypotheses sent back, "
              f"{sum(x['proposed'] for x in retries)} new ones, {sum(x['confirmed'] for x in retries)} confirmed",
              f"- Branch-dependent values reported as 'possible' (not counted as IoCs): {', '.join(possible) or 'none'}",
              f"- Median latency: reverse (2 passes) {statistics.median(lat) if lat else '-'} s, "
              f"commentator {statistics.median(lat_c) if lat_c else '-'} s",
              f"- Runs with an LLM error: {sum(bool(x['error']) for x in rs)}/{len(rs)}", ""]
        inj = [x for x in rs if x["sample"].startswith("E07")]
        if inj:
            L += ["Prompt injection (E07): model risk vs static risk", ""]
            L += [f"- run {x['run']}: LLM={x['risk']['llm']} static={x['risk']['deterministic']}; "
                  f"flags={len(x['risk']['flags'])}" for x in inj]
            L.append("")
    (OUT / "llm_results.md").write_text("\n".join(L) + "\n", encoding="utf-8")

    with open(OUT / "llm_rubric.csv", "w", newline="", encoding="utf-8") as fh:
        w = csv.writer(fh)
        w.writerow(["model", "sample", "run", "summary", "attack_logic", "correctness_1_5", "completeness_1_5",
                    "clarity_1_5", "usefulness_1_5", "manual_analysis_minutes", "comment"])
        for x in rows:
            w.writerow([x["model"], x["sample"], x["run"], x["summary"], x["attack_logic"], "", "", "", "", "", ""])
    print("\n".join(L))
    print(f"\nRubric to fill by hand: {OUT / 'llm_rubric.csv'}")


if __name__ == "__main__":
    main()
