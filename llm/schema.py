"""
schema.py — validate and coerce the LLM JSON answers (pass 1 and pass 2).

Small models drift from the requested schema (string instead of list, risk level
in lower case, renamed keys...). Every field is coerced to the expected type and
each correction is recorded, so the evaluation can report schema compliance.
"""

from typing import Any, Dict, List, Tuple

RISK_LEVELS = ("LOW", "MEDIUM", "HIGH", "CRITICAL")
IOC_KEYS = ("ips", "domains", "registry_keys")
HYP_KEYS = ("function", "method", "target", "length", "key", "key_ref", "key_length",
            "alphabet", "alphabet_ref", "expected", "lines", "reason")


def _as_list(v: Any) -> List:
    if v is None:
        return []
    if isinstance(v, list):
        return v
    if isinstance(v, str):
        return [x.strip() for x in v.split(",") if x.strip()]
    return [v]


def _core(obj: Dict, issues: List[str]) -> Dict[str, Any]:
    out: Dict[str, Any] = {}
    for key in ("summary", "attack_logic", "pseudo_code", "notes"):
        v = obj.get(key, "")
        if isinstance(v, (list, dict)):
            issues.append(f"{key}: expected string")
            v = "\n".join(map(str, v)) if isinstance(v, list) else str(v)
        out[key] = ("" if v is None else str(v)).strip()
    if not out["summary"]:
        issues.append("summary: missing")
    funcs = []
    for f in _as_list(obj.get("functions")):
        if isinstance(f, dict) and f.get("name"):
            funcs.append({"name": str(f["name"]).strip(), "role": str(f.get("role", "")),
                          "lines": str(f.get("lines", ""))})
        else:
            issues.append("functions: malformed entry dropped")
    out["functions"] = funcs
    out["suspicious_apis"] = [str(x) for x in _as_list(obj.get("suspicious_apis", obj.get("suspicious_functions")))]
    risk = str(obj.get("risk_level", "")).strip().upper()
    if risk not in RISK_LEVELS:
        issues.append(f"risk_level: invalid value '{obj.get('risk_level')}'")
        risk = "UNKNOWN"
    out["risk_level"] = risk
    return out


def _iocs(v: Any, issues: List[str]) -> Dict[str, List[str]]:
    if not isinstance(v, dict):
        if v not in (None, {}):
            issues.append("iocs: expected object")
        v = {}
    return {k: [str(x) for x in _as_list(v.get(k)) if str(x).strip()] for k in IOC_KEYS}


def validate_pass1(obj: Any) -> Tuple[Dict, List[str]]:
    issues: List[str] = []
    if not isinstance(obj, dict):
        return validate_pass1({})[0], ["answer is not a JSON object"]
    out = _core(obj, issues)
    out["iocs"] = _iocs(obj.get("iocs_seen", obj.get("iocs_mentioned", obj.get("iocs"))), issues)
    hyps = []
    for h in _as_list(obj.get("decoding_hypotheses")):
        if isinstance(h, dict) and h.get("method"):
            hyps.append({k: h.get(k) for k in HYP_KEYS})
        elif h:
            issues.append("decoding_hypotheses: malformed entry dropped")
    out["decoding_hypotheses"] = hyps
    return out, issues


def validate_pass2(obj: Any) -> Tuple[Dict, List[str]]:
    issues: List[str] = []
    if not isinstance(obj, dict):
        return validate_pass2({})[0], ["answer is not a JSON object"]
    out = _core(obj, issues)
    out["iocs"] = _iocs(obj.get("iocs", obj.get("iocs_seen", obj.get("iocs_mentioned"))), issues)
    return out, issues


def validate(obj: Any) -> Tuple[Dict, List[str]]:     # v2 name kept for callers
    return validate_pass2(obj)
