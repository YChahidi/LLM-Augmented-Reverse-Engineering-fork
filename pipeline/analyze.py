"""
pipeline/analyze.py — the one analysis pipeline used by the API, the UI, the CLI
and the evaluation scripts.

    decompiled pseudo-C (+ data appendix)
      1. deterministic extraction      extractor.extract_detailed
      2. ATT&CK mapping + risk          mitre.mapper (no LLM involved)
      3. LLM explanation                llm.ollama_client  (context = code + extractor facts)
      4. anti-hallucination             verification.verifier
      5. STIX 2.1                       export.stix_export   (deterministic IoCs only)

    python pipeline/analyze.py <file.c> [--no-llm] [--model qwen2.5-coder:7b]
"""

import json
import re
import sys
import time
from pathlib import Path
from typing import Dict, List, Optional

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from extractor.extractor import extract_detailed                          # noqa: E402
from mitre.mapper import CODE_RULES, deterministic_risk, map_mitre        # noqa: E402
from verification.verifier import verify_llm_iocs                         # noqa: E402
from export.stix_export import generate_stix_bundle                       # noqa: E402
from preprocessing.cleaner import strip_comments                          # noqa: E402
from preprocessing.data_appendix import MARKER                            # noqa: E402
from preprocessing.splitter import split_functions                        # noqa: E402
from llm import config, ollama_client, prompts, schema                    # noqa: E402

RISK_ORDER = ["LOW", "MEDIUM", "HIGH", "CRITICAL"]


def _code_for_llm(code: str, det: Dict, budget: int) -> (str, int):
    """Comment-free code without the data appendix; if too long, keep the functions
    that carry evidence (IoC lines, suspicious APIs, referenced data) first."""
    body = code.split(MARKER)[0]
    clean = strip_comments(body)
    clean = re.sub(r"\n\s*\n+", "\n\n", clean)       # comment removal leaves blank lines
    if len(clean) <= budget:
        return clean, 0
    funcs = split_functions(clean)
    ev_funcs = {e["function"] for t in det["iocs"] for i in det["iocs"][t] for e in i["evidence"]}
    data_syms = {f"{int(d['address'], 16):x}" for d in det.get("decoded_strings", []) if d.get("address")}

    def score(f):
        s = 10 if f.name in ev_funcs else 0
        s += 5 * sum(bool(re.search(p, f.text)) for p, *_ in CODE_RULES)
        s += 3 if any(a in f.text for a in data_syms) else 0
        s += 2 if f.name in ("main", "WinMain", "entry") else 0
        return s

    ranked = sorted(funcs, key=score, reverse=True)
    keep, size = set(), 0
    for f in ranked:
        if size + len(f.text) > budget:
            continue
        keep.add(f.name)
        size += len(f.text)
    kept = [f.text for f in funcs if f.name in keep]
    return "\n\n".join(kept), len(funcs) - len(kept)


def _fallback_explanation(det: Dict, techniques: List[Dict]) -> Dict:
    """No LLM available: a factual summary built only from deterministic results."""
    t_names = ", ".join(sorted({t["technique"].split(":")[0] for t in techniques})) or "no notable technique"
    n = {k: len(v) for k, v in det["iocs"].items()}
    return {
        "summary": f"[no LLM] Static facts only: {n['ips']} IP(s), {n['domains']} domain(s), "
                   f"{n['registry_keys']} registry key(s); techniques: {t_names}.",
        "attack_logic": "", "pseudo_code": "", "functions": [], "suspicious_apis": [],
        "iocs_mentioned": {k: [i["value"] for i in v] for k, v in det["iocs"].items()},
        "risk_level": "UNKNOWN", "notes": "LLM not used (offline or skipped).",
    }


def analyze(code: str, model: Optional[str] = None, use_llm: bool = True,
            sample_name: str = "decompiled_sample.c") -> Dict:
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
    simple = {t: [i["value"] for i in det["iocs"][t]] for t in det["iocs"]}

    llm_meta = {"used": False, "model": None, "error": None, "metrics": {}, "schema_issues": [],
                "functions_omitted": 0}
    explanation = None
    if use_llm and ollama_client.is_alive():
        llm_code, omitted = _code_for_llm(code, det, config.MAX_PROMPT_CHARS)
        llm_meta["functions_omitted"] = omitted
        res = ollama_client.generate_json(prompts.SYSTEM_PROMPT,
                                          prompts.build_user_prompt(llm_code, det, det["decoded_strings"]),
                                          model)
        llm_meta.update(model=model or config.DEFAULT_MODEL, metrics=res.get("metrics", {}))
        if res["ok"]:
            explanation, llm_meta["schema_issues"] = schema.validate(res["data"])
            llm_meta["used"] = True
        else:
            llm_meta["error"] = res["error"]
    elif use_llm:
        llm_meta["error"] = "Ollama not reachable at " + config.OLLAMA_URL
    if explanation is None:
        explanation = _fallback_explanation(det, techniques)

    verification = verify_llm_iocs(explanation["iocs_mentioned"], code, simple) if llm_meta["used"] else None

    risk_llm = explanation["risk_level"]
    risk_flags = []
    if llm_meta["used"] and risk_llm in RISK_ORDER and \
            RISK_ORDER.index(risk_det) - RISK_ORDER.index(risk_llm) >= 2:
        risk_flags.append(f"LLM rated the sample {risk_llm} but static evidence says {risk_det}: "
                          "possible manipulation of the model (see prompt-injection check).")

    stix = generate_stix_bundle(iocs=simple, mitre_mappings=techniques,
                                llm_analysis={**explanation, "risk_level": risk_det},
                                sample_name=sample_name)
    return {
        "sample_name": sample_name,
        "iocs": det["iocs"],                       # each IoC with its evidence (line, function, method)
        "iocs_simple": simple,
        "decoded_strings": det["decoded_strings"],
        "discarded_candidates": det["discarded"],
        "mitre": techniques,
        "risk": {"final": risk_det, "deterministic": risk_det, "llm": risk_llm, "flags": risk_flags},
        "explanation": explanation,
        "llm": llm_meta,
        "verification": verification,
        "timing": {"extraction_s": round(t_extract, 3), "total_s": round(time.time() - t0, 2)},
        "stix_bundle": stix,
    }


if __name__ == "__main__":
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if not args:
        print(__doc__)
        sys.exit(1)
    model = sys.argv[sys.argv.index("--model") + 1] if "--model" in sys.argv else None
    if model in args:
        args.remove(model)
    res = analyze(Path(args[0]).read_text(errors="ignore"), model=model,
                  use_llm="--no-llm" not in sys.argv, sample_name=Path(args[0]).name)
    res.pop("stix_bundle")
    print(json.dumps(res, indent=2, ensure_ascii=False))
