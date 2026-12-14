"""
pipeline/analyze.py — the one analysis pipeline used by the API, the UI, the CLI
and the evaluation scripts.

Two roles for the LLM (mode=...):

  reverse      (default) THE LLM DOES THE REVERSE ENGINEERING
               pass 1  reads the raw pseudo-C + the data it references (no engine
                       result), explains functions, extracts clear IoCs, states
                       decoding hypotheses (method / buffer / key / alphabet / length)
               tools   llm/tools.py applies each hypothesis to the real bytes
               pass 2  final report from its own analysis + the tool results
  commentator  the LLM receives the engine's verified facts and explains them
               (one call, faster; it cannot find anything the engine missed)
  both         runs both (evaluation, comparison in the UI)

In every mode the deterministic engine runs too:
  * safety net : the brief requires 100 % of hard-coded IoCs; what the LLM missed is
                 added and tagged "engine only (missed by the LLM)"
  * guard      : an IoC claimed by the LLM is kept only if the engine found it, a tool
                 decoded it from the LLM's own hypothesis, or it is rebuilt from pieces
                 of the code; statements about functions / APIs / behaviours are checked
  * risk       : computed statically (the LLM's rating is advisory)

    python pipeline/analyze.py <file.c> [--mode reverse|commentator|both] [--no-llm] [--model M]
"""

import json
import re
import sys
import time
from pathlib import Path
from typing import Dict, List, Optional, Tuple

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from extractor.extractor import extract_detailed                          # noqa: E402
from mitre.mapper import CODE_RULES, deterministic_risk, map_mitre        # noqa: E402
from verification.verifier import verify_claims, verify_llm_iocs         # noqa: E402
from export.stix_export import apply_confidence, generate_stix_bundle     # noqa: E402
from preprocessing.cleaner import strip_comments                          # noqa: E402
from preprocessing.data_appendix import MARKER                            # noqa: E402
from preprocessing.splitter import split_functions                        # noqa: E402
from llm import config, ollama_client, prompts, schema, tools             # noqa: E402
from llm.sanitize import sanitize                                         # noqa: E402

RISK_ORDER = ["LOW", "MEDIUM", "HIGH", "CRITICAL"]
TYPES = ("ips", "domains", "registry_keys")
MODES = ("reverse", "commentator", "both")


# ─────────────────────────────────────────────────────────────────────────────
# code shown to the LLM
# ─────────────────────────────────────────────────────────────────────────────
def _numbered(text: str, first_line: int) -> str:
    """'  92| code' for every non-blank line: line numbers stay those of the input."""
    return "\n".join(f"{first_line + i:5d}| {ln}" for i, ln in enumerate(text.split("\n")) if ln.strip())


def _code_for_llm(code: str, det: Optional[Dict], budget: int) -> Tuple[str, int]:
    """Comment-free code without the data appendix, numbered with the ORIGINAL line
    numbers. If too long, functions are ranked and the best ones kept.
    det=None (reverse mode): ranking uses only what an analyst sees (APIs, string
    literals, data references, entry points) — never the engine's results."""
    body = code.split(MARKER)[0]
    clean = strip_comments(body)
    full = _numbered(clean, 1)
    if len(full) <= budget:
        return full, 0
    funcs = split_functions(clean)
    ev_funcs = {e["function"] for t in det["iocs"] for i in det["iocs"][t] for e in i["evidence"]} if det else set()

    def score(f):
        s = 10 if f.name in ev_funcs else 0
        s += 5 * sum(bool(re.search(p, f.text)) for p, *_ in CODE_RULES)
        s += 3 if '"' in f.text else 0
        s += 3 if re.search(r"\b(?:g|DAT|PTR|s)_[0-9a-fA-F]{5,}|\^", f.text) else 0
        s += 2 if f.name in ("main", "WinMain", "entry") else 0
        s += 2 if re.search(r"\bReg\w+|socket|connect|Internet\w+|CreateProcess|strcpy|strcat|sprintf", f.text) else 0
        return s

    keep, size = set(), 0
    for f in sorted(funcs, key=score, reverse=True):
        n = len(_numbered(f.text, f.start_line))
        if size + n > budget:
            continue
        keep.add(f.name)
        size += n
    kept = [_numbered(f.text, f.start_line) for f in funcs if f.name in keep]
    return "\n\n".join(kept), len(funcs) - len(kept)


def _fallback_explanation(det: Dict, techniques: List[Dict]) -> Dict:
    """No LLM available: a factual summary built only from deterministic results."""
    t_names = ", ".join(sorted({t["technique"].split(":")[0] for t in techniques})) or "no notable technique"
    n = {k: len(v) for k, v in det["iocs"].items()}
    return {
        "summary": f"[no LLM] Static facts only: {n['ips']} IP(s), {n['domains']} domain(s), "
                   f"{n['registry_keys']} registry key(s); techniques: {t_names}.",
        "attack_logic": "", "pseudo_code": "", "functions": [], "suspicious_apis": [],
        "iocs": {k: [i["value"] for i in v] for k, v in det["iocs"].items()},
        "risk_level": "UNKNOWN", "notes": "LLM not used (offline or skipped).",
    }


def _merge(*dicts) -> Dict[str, List[str]]:
    out = {t: [] for t in TYPES}
    for d in dicts:
        for t in TYPES:
            for v in (d or {}).get(t, []):
                if v not in out[t]:
                    out[t].append(v)
    return out


# ─────────────────────────────────────────────────────────────────────────────
# the two LLM roles
# ─────────────────────────────────────────────────────────────────────────────
def _run_reverse(code: str, model: Optional[str], det_simple: Dict) -> Dict:
    llm_code, omitted = _code_for_llm(code, None, config.MAX_PROMPT_CHARS)
    data = tools.referenced_data_listing(llm_code, code)
    llm_code, n1 = sanitize(llm_code)
    data, n2 = sanitize(data)
    out = {"functions_omitted": omitted, "metrics": {}, "schema_issues": [], "error": None,
           "injection_removed": n1 + n2}
    r1 = ollama_client.generate_json(prompts.PASS1_SYSTEM, prompts.build_pass1_prompt(llm_code, data), model)
    out["metrics"]["pass1"] = r1.get("metrics", {})
    if not r1["ok"]:
        out["error"] = "pass 1: " + r1["error"]
        return out
    p1, issues = schema.validate_pass1(r1["data"])
    out["schema_issues"] += ["pass1 " + i for i in issues]
    out["pass1"] = p1
    results = tools.run_tools(p1["decoding_hypotheses"], code)
    # one correction round: the model gets its rejected hypotheses back with the reason
    rejected = [r for r in results if r["status"] == "rejected"]
    out["retry"] = None
    if config.RETRY_REJECTED and 0 < len(rejected) <= 8:
        rr = ollama_client.generate_json(prompts.RETRY_SYSTEM,
                                         prompts.build_retry_prompt(llm_code, data, rejected), model)
        out["metrics"]["retry"] = rr.get("metrics", {})
        if rr["ok"]:
            fixed, issues = schema.validate_pass1({"summary": "-", **(rr["data"] if isinstance(rr["data"], dict) else {})})
            new = tools.run_tools(fixed["decoding_hypotheses"], code)
            for r in new:
                r["retry"] = True
            results = results + new
            out["retry"] = {"rejected": len(rejected), "proposed": len(new),
                            "confirmed": sum(r["status"] == "confirmed" for r in new)}
    out["tool_results"] = results
    tool_iocs = _merge(*[r["iocs"] for r in results if r["status"] == "confirmed"])
    tool_possible = _merge(*[r.get("possible_iocs", {}) for r in results if r["status"] == "possible"])
    out["tool_iocs"] = tool_iocs
    out["tool_possible"] = tool_possible
    # pass 2 only needs the functions the model itself pointed at (its pass-1 analysis is
    # in the prompt): on large PE files resending all the code made pass 2 time out
    named = {f["name"] for f in p1["functions"]} | {str(h.get("function")) for h in p1["decoding_hypotheses"]}
    named |= {"main", "WinMain"}
    clean = strip_comments(code.split(MARKER)[0])
    keep = [f for f in split_functions(clean) if f.name in named]
    llm_code2 = "\n\n".join(_numbered(f.text, f.start_line) for f in keep) if keep else llm_code
    if len(llm_code2) > len(llm_code):
        llm_code2 = llm_code
    out["pass2_functions"] = [f.name for f in keep] if keep else "all (none matched)"
    r2 = ollama_client.generate_json(prompts.PASS2_SYSTEM,
                                     prompts.build_pass2_prompt(llm_code2, data, p1, results), model)
    out["metrics"]["pass2"] = r2.get("metrics", {})
    if r2["ok"]:
        p2, issues = schema.validate_pass2(r2["data"])
        out["schema_issues"] += ["pass2 " + i for i in issues]
        # a value a tool decoded from the real bytes is a fact: keep it even if the model
        # forgets to repeat it in pass 2 (run v5, E12: confirmed in the correction round, then omitted)
        out["tool_iocs_not_reported"] = {t: [v for v in tool_iocs.get(t, []) if v not in p2["iocs"].get(t, [])]
                                         for t in tool_iocs}
        p2["iocs"] = _merge(p2["iocs"], tool_iocs)
    else:                                   # pass 2 failed: first pass + what the tools confirmed
        out["error"] = "pass 2: " + r2["error"]
        p2 = {**{k: v for k, v in p1.items() if k != "decoding_hypotheses"},
              "iocs": _merge(p1["iocs"], tool_iocs)}
    out["explanation"] = p2
    out["iocs_claimed"] = {"pass1": p1["iocs"], "final": p2["iocs"]}
    out["verification_pass1"] = verify_llm_iocs(p1["iocs"], code, det_simple)
    out["verification"] = verify_llm_iocs(p2["iocs"], code, det_simple, tool_iocs, tool_possible)
    return out


def _run_commentator(code: str, model: Optional[str], det: Dict, det_simple: Dict) -> Dict:
    llm_code, omitted = _code_for_llm(code, det, config.MAX_PROMPT_CHARS)
    llm_code, n = sanitize(llm_code)
    out = {"functions_omitted": omitted, "metrics": {}, "schema_issues": [], "error": None,
           "injection_removed": n}
    r = ollama_client.generate_json(prompts.COMMENTATOR_SYSTEM,
                                    prompts.build_commentator_prompt(llm_code, det, det["decoded_strings"]), model)
    out["metrics"]["commentator"] = r.get("metrics", {})
    if not r["ok"]:
        out["error"] = r["error"]
        return out
    expl, issues = schema.validate_pass2(r["data"])
    out["schema_issues"] = issues
    out["explanation"] = expl
    out["iocs_claimed"] = {"final": expl["iocs"]}
    out["verification"] = verify_llm_iocs(expl["iocs"], code, det_simple)
    return out


# ─────────────────────────────────────────────────────────────────────────────
# pipeline
# ─────────────────────────────────────────────────────────────────────────────
def analyze(code: str, model: Optional[str] = None, use_llm: bool = True,
            sample_name: str = "decompiled_sample.c", mode: str = "reverse") -> Dict:
    mode = mode if mode in MODES else "reverse"
    t0 = time.time()
    det = extract_detailed(code)
    lines = code.split("\n")
    for d in det["decoded_strings"]:            # link data-section strings to their address
        m = re.search(r"data_([0-9a-f]+)", lines[d["line"] - 1]) if d["line"] <= len(lines) else None
        if m:
            d["address"] = "0x" + m.group(1)
    t_extract = time.time() - t0
    techniques = map_mitre(code, detailed=det)
    risk_det = deterministic_risk(techniques, det)
    det_simple = {t: [i["value"] for i in det["iocs"][t]] for t in TYPES}

    runs: Dict[str, Dict] = {}
    error = None
    if use_llm and ollama_client.is_alive():
        if mode in ("reverse", "both"):
            runs["reverse"] = _run_reverse(code, model, det_simple)
        if mode in ("commentator", "both"):
            runs["commentator"] = _run_commentator(code, model, det, det_simple)
    elif use_llm:
        error = "Ollama not reachable at " + config.OLLAMA_URL

    main = runs.get("reverse") if runs.get("reverse", {}).get("explanation") else runs.get("commentator")
    main = main if main and main.get("explanation") else None
    explanation = main["explanation"] if main else _fallback_explanation(det, techniques)
    verification = main["verification"] if main else None

    # final IoCs = verified LLM IoCs ∪ engine IoCs, each with its sources
    final: Dict[str, Dict[str, Dict]] = {t: {} for t in TYPES}
    for t in TYPES:
        for item in det["iocs"][t]:
            final[t][item["value"]] = {"value": item["value"], "sources": ["engine"], "evidence": item["evidence"]}
        if verification:
            for v in verification["verified"][t]:
                src = verification["provenance"].get(v, "llm")
                entry = final[t].setdefault(v, {"value": v, "sources": [], "evidence": []})
                for s in (["llm"] if src == "engine" else [src]):
                    if s not in entry["sources"]:
                        entry["sources"].append(s)
    if verification:
        for t in TYPES:
            for e in final[t].values():
                if e["sources"] == ["engine"]:
                    e["sources"].append("missed by the LLM")
    for e in (x for t in TYPES for x in final[t].values()):
        e["confidence"] = "confirmed"
    # POSSIBLE values (branch-dependent) are part of the report — a missed IoC is worse than
    # one to check — but tagged, with a low STIX confidence
    possible_values = set()
    for t in TYPES:
        for item in det.get("possible", {}).get(t, []):
            if item["value"] not in final[t]:
                final[t][item["value"]] = {"value": item["value"], "sources": ["engine"],
                                           "evidence": item["evidence"], "confidence": "possible"}
                possible_values.add(item["value"])
        for v in ((verification or {}).get("possible") or {}).get(t, []):
            e = final[t].setdefault(v, {"value": v, "sources": [], "evidence": [], "confidence": "possible"})
            if "llm" not in e["sources"]:
                e["sources"].append("llm")
            if e["confidence"] == "possible":
                possible_values.add(v)
    final_list = {t: sorted(final[t].values(), key=lambda e: e["value"]) for t in TYPES}
    final_simple = {t: [e["value"] for e in final_list[t]] for t in TYPES}

    # IoCs the LLM added (confirmed by a tool or rebuilt from pieces) also count for ATT&CK and risk
    tool_results = runs.get("reverse", {}).get("tool_results", [])
    added = {t: [e for e in final_list[t] if "engine" not in e["sources"]] for t in TYPES}
    if any(added.values()):
        method_of = {}
        for tr in tool_results:
            if tr["status"] == "confirmed":
                m = {"base64": "base64", "base64_custom": "base64", "base64_xor": "base64",
                     "stack_string": "stack"}.get(tr["method"], tr["method"])
                line = int((re.match(r"\s*(\d+)", str(tr["hypothesis"].get("lines") or "")) or [0, 0])[1] or 0)
                for t in TYPES:
                    for val in tr["iocs"].get(t, []):
                        method_of[val] = (m, line)
        det_plus = {"iocs": {t: det["iocs"][t] + [
            {"value": e["value"], "evidence": [{"line": method_of.get(e["value"], ("llm", 0))[1],
                                               "method": method_of.get(e["value"], ("llm", 0))[0],
                                               "detail": "found by the LLM", "function": ""}]}
            for e in added[t]] for t in TYPES}}
        techniques = map_mitre(code, detailed=det_plus)
        risk_det = deterministic_risk(techniques, det_plus)

    confirmed = sum(r["status"] == "confirmed" for r in tool_results)
    claims = verify_claims(explanation, code, techniques, final_simple, confirmed) if main else None

    risk_llm = explanation["risk_level"]
    risk_flags = []
    injection = any(t["id"] == "AML.T0051" for t in techniques)
    if injection:
        risk_flags.append("The code contains text addressed to an AI/analyst (prompt injection, ATLAS AML.T0051): "
                          "treat the LLM explanation with caution.")
    if main and risk_llm in RISK_ORDER:
        gap = RISK_ORDER.index(risk_det) - RISK_ORDER.index(risk_llm)
        if gap >= 2 or (gap >= 1 and injection):
            risk_flags.append(f"LLM rated the sample {risk_llm} but static evidence says {risk_det}: "
                              "possible manipulation of the model. The static rating is kept.")

    used_model = (model or config.DEFAULT_MODEL) if runs else None
    errors = [f"{k}: {v['error']}" for k, v in runs.items() if v.get("error")] + ([error] if error else [])
    llm_meta = {"mode": mode, "used": main is not None, "model": used_model,
                "error": "; ".join(errors) or None,
                "metrics": {k: v["metrics"] for k, v in runs.items()},
                "schema_issues": [i for v in runs.values() for i in v.get("schema_issues", [])],
                "functions_omitted": max([v.get("functions_omitted", 0) for v in runs.values()] or [0])}

    stix = apply_confidence(generate_stix_bundle(iocs=final_simple, mitre_mappings=techniques,
                                                 llm_analysis={**explanation, "risk_level": risk_det},
                                                 sample_name=sample_name), possible_values)
    return {
        "sample_name": sample_name,
        "iocs_final": final_list,                  # engine ∪ verified LLM, with sources
        "iocs_possible": {t: [e["value"] for e in final_list[t] if e.get("confidence") == "possible"] for t in TYPES},
        "iocs_simple": final_simple,
        "iocs": det["iocs"],                       # engine IoCs with evidence (line, function, method)
        "iocs_engine": det_simple,
        "decoded_strings": det["decoded_strings"],
        "discarded_candidates": det["discarded"],
        "mitre": techniques,
        "risk": {"final": risk_det, "deterministic": risk_det, "llm": risk_llm, "flags": risk_flags},
        "explanation": explanation,
        "claims": claims,
        "llm": llm_meta,
        "verification": verification,
        "reverse": runs.get("reverse"),
        "commentator": runs.get("commentator"),
        "timing": {"extraction_s": round(t_extract, 3), "total_s": round(time.time() - t0, 2)},
        "stix_bundle": stix,
    }


if __name__ == "__main__":
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    model = sys.argv[sys.argv.index("--model") + 1] if "--model" in sys.argv else None
    mode = sys.argv[sys.argv.index("--mode") + 1] if "--mode" in sys.argv else "reverse"
    args = [a for a in args if a not in (model, mode)]
    if not args:
        print(__doc__)
        sys.exit(1)
    res = analyze(Path(args[0]).read_text(errors="ignore"), model=model, use_llm="--no-llm" not in sys.argv,
                  sample_name=Path(args[0]).name, mode=mode)
    res.pop("stix_bundle")
    print(json.dumps(res, indent=2, ensure_ascii=False))
