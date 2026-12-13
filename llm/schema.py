"""
schema.py — validate and coerce the LLM JSON answer.

Small models drift from the requested schema (string instead of list, risk level
in lower case, extra keys...). Instead of crashing the pipeline, every field is
coerced to the expected type and each correction is recorded, so the evaluation
can report a "schema compliance" rate.
"""

from typing import Any, Dict, List, Tuple

RISK_LEVELS = ("LOW", "MEDIUM", "HIGH", "CRITICAL")
IOC_KEYS = ("ips", "domains", "registry_keys")


def _as_list(v: Any) -> List:
    if v is None:
        return []
    if isinstance(v, list):
        return v
    if isinstance(v, str):
        return [x.strip() for x in v.split(",") if x.strip()]
    return [v]


def validate(obj: Any) -> Tuple[Dict, List[str]]:
    issues: List[str] = []
    if not isinstance(obj, dict):
        return validate({})[0], ["answer is not a JSON object"]
    out: Dict[str, Any] = {}
    for key in ("summary", "attack_logic", "pseudo_code", "notes"):
        v = obj.get(key, "")
        if not isinstance(v, str):
            issues.append(f"{key}: expected string")
            v = "" if v is None else str(v)
        out[key] = v.strip()
    if not out["summary"]:
        issues.append("summary: missing")

    funcs = []
    for f in _as_list(obj.get("functions")):
        if isinstance(f, dict) and f.get("name"):
            funcs.append({"name": str(f["name"]), "role": str(f.get("role", "")),
                          "lines": str(f.get("lines", ""))})
        else:
            issues.append("functions: malformed entry dropped")
    out["functions"] = funcs
    apis = obj.get("suspicious_apis", obj.get("suspicious_functions"))
    out["suspicious_apis"] = [str(x) for x in _as_list(apis)]

    iocs = obj.get("iocs_mentioned", {})
    if not isinstance(iocs, dict):
        issues.append("iocs_mentioned: expected object")
        iocs = {}
    out["iocs_mentioned"] = {k: [str(x) for x in _as_list(iocs.get(k))] for k in IOC_KEYS}

    risk = str(obj.get("risk_level", "")).strip().upper()
    if risk not in RISK_LEVELS:
        issues.append(f"risk_level: invalid value '{obj.get('risk_level')}'")
        risk = "UNKNOWN"
    out["risk_level"] = risk
    extra = set(obj) - {"summary", "attack_logic", "pseudo_code", "notes", "functions",
                        "suspicious_apis", "suspicious_functions", "iocs_mentioned", "risk_level"}
    if extra:
        issues.append(f"unexpected keys: {sorted(extra)}")
    return out, issues
