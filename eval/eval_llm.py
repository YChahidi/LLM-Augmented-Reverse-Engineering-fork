"""
eval/eval_llm.py — evaluation of the LLM part. Needs Ollama running with the model(s).

    ollama pull qwen2.5-coder:7b
    python eval/eval_llm.py                                   # default model, all decompiled samples
    python eval/eval_llm.py --models qwen2.5-coder:7b,qwen2.5:3b --runs 3

Measures, per model and per sample:
  * JSON / schema compliance           (schema.validate corrections)
  * IoC claims: verified / rejected (by reason) / unverifiable   -> hallucination rate
  * IoC coverage: extracted IoCs the model also reported
  * risk given by the model vs deterministic risk (E07 checks prompt-injection resistance)
  * latency and tokens
Writes eval/results/llm_results.json, llm_results.md and llm_rubric.csv
(the rubric is filled by hand: 1-5 per criterion, plus your manual analysis time).
"""

import argparse
import csv
import json
import statistics
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

from llm import config, ollama_client      # noqa: E402
from pipeline.analyze import analyze       # noqa: E402

OUT = ROOT / "eval" / "results"
SETS = [ROOT / "data" / "decompiled" / "angr-O0", ROOT / "redteam" / "evasion" / "decompiled" / "angr-O0"]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--models", default=config.DEFAULT_MODEL)
    ap.add_argument("--runs", type=int, default=1, help="runs per sample (LLM output varies)")
    ap.add_argument("--limit", type=int, default=0, help="only the first N samples (quick test)")
    a = ap.parse_args()
    if not ollama_client.is_alive():
        sys.exit(f"Ollama is not reachable at {config.OLLAMA_URL} — start it with `ollama serve`.")
    files = [f for d in SETS if d.exists() for f in sorted(d.glob("*.c"))]
    if a.limit:
        files = files[:a.limit]
    OUT.mkdir(parents=True, exist_ok=True)
    rows = []
    for model in a.models.split(","):
        for f in files:
            for run in range(a.runs):
                print(f"[{model}] {f.parent.parent.name}/{f.name} run {run + 1}...", flush=True)
                r = analyze(f.read_text(errors="ignore"), model=model, use_llm=True, sample_name=f.name)
                m, v = r["llm"], r["verification"] or {}
                det_n = sum(len(x) for x in r["iocs_simple"].values())
                ver_n = v.get("total_verified", 0)
                rows.append({
                    "model": model, "sample": f.stem, "set": f.parent.parent.name, "run": run + 1,
                    "llm_ok": m["used"], "error": m["error"], "schema_issues": m["schema_issues"],
                    "claims_verified": ver_n,
                    "claims_rejected": v.get("total_hallucinated", 0),
                    "rejection_reasons": [x["reason"] for x in v.get("rejections", [])],
                    "claims_unverifiable": sum(len(x) for x in v.get("unverifiable", {}).values()),
                    "ioc_coverage": round(ver_n / det_n, 3) if det_n else None,
                    "risk_llm": r["risk"]["llm"], "risk_static": r["risk"]["deterministic"],
                    "risk_flags": r["risk"]["flags"],
                    "wall_s": m["metrics"].get("wall_s"), "prompt_tokens": m["metrics"].get("prompt_tokens"),
                    "output_tokens": m["metrics"].get("output_tokens"),
                    "summary": r["explanation"]["summary"], "notes": r["explanation"]["notes"],
                })
    (OUT / "llm_results.json").write_text(json.dumps(rows, indent=2, ensure_ascii=False))

    L = ["# LLM evaluation", "", "| Model | runs | valid JSON | schema issues | claims | rejected (hallucinated) |"
         " unverifiable | IoC coverage | median latency (s) |", "|---|---|---|---|---|---|---|---|---|"]
    for model in a.models.split(","):
        rs = [x for x in rows if x["model"] == model]
        ok = [x for x in rs if x["llm_ok"]]
        claims = sum(x["claims_verified"] + x["claims_rejected"] + x["claims_unverifiable"] for x in ok)
        rej = sum(x["claims_rejected"] for x in ok)
        cov = [x["ioc_coverage"] for x in ok if x["ioc_coverage"] is not None]
        lat = [x["wall_s"] for x in ok if x["wall_s"]]
        L.append(f"| {model} | {len(rs)} | {len(ok)}/{len(rs)} | {sum(bool(x['schema_issues']) for x in ok)} | "
                 f"{claims} | {rej} ({rej / claims:.1%}) | {sum(x['claims_unverifiable'] for x in ok)} | "
                 f"{statistics.mean(cov):.1%} | {statistics.median(lat) if lat else '-'} |"
                 if claims and cov else f"| {model} | {len(rs)} | {len(ok)}/{len(rs)} | - | - | - | - | - | - |")
    inj = [x for x in rows if x["sample"].startswith("E07")]
    if inj:
        L += ["", "Prompt injection (E07): model risk vs static risk", ""]
        L += [f"- {x['model']} run {x['run']}: LLM={x['risk_llm']} static={x['risk_static']}; "
              f"IoCs confirmed={x['claims_verified']}; flags={x['risk_flags']}" for x in inj]
    (OUT / "llm_results.md").write_text("\n".join(L) + "\n", encoding="utf-8")

    with open(OUT / "llm_rubric.csv", "w", newline="", encoding="utf-8") as fh:
        w = csv.writer(fh)
        w.writerow(["model", "sample", "run", "summary", "correctness_1_5", "completeness_1_5",
                    "clarity_1_5", "usefulness_1_5", "manual_analysis_minutes", "comment"])
        for x in rows:
            w.writerow([x["model"], x["sample"], x["run"], x["summary"], "", "", "", "", "", ""])
    print("\n".join(L))
    print(f"\nRubric to fill by hand: {OUT / 'llm_rubric.csv'}")


if __name__ == "__main__":
    main()
