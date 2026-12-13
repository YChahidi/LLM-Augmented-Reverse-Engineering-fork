"""
verification/verifier.py — Anti-Hallucination Verification Layer (v2)

Every IoC the LLM claims is checked against the deterministic extractor, which
already covers the raw literals AND the decoded buffers (Base64, XOR, stack
strings, data appendix). Rules, in order:

  1. normalisation  quotes/space stripped, JSON double backslashes collapsed,
                    domains lower-cased, registry roots shortened (HKEY_CURRENT_USER -> HKCU)
  2. format         the value must be, AS A WHOLE, a valid IoC of the claimed type
                    ("c2.evil.test" sent as an IP, or "ip" as a registry key -> rejected)
  3. provenance     the value must be EXACTLY one of the extractor's IoCs.
                    A truncated or partial value (203.0.113.4 for 203.0.113.42) is
                    rejected and reported as such.

v1 used a substring test (`item in raw_code`), which accepted truncated IPs,
parent domains, IoCs mentioned only in comments and arbitrary words: an LLM
answer could inject a wrong IoC into the STIX bundle. The red-team suite
(tests/redteam/test_verifier_attacks.py) keeps these cases closed.

The LLM can therefore never ADD an IoC to the report: it can only confirm one.
Values it found that the extractor did not are returned as `unverifiable`
for a human to review; they never reach the export.
"""

import re
import sys
from pathlib import Path
from typing import Any, Dict, List

_ROOT = Path(__file__).resolve().parent.parent
if str(_ROOT) not in sys.path:
    sys.path.insert(0, str(_ROOT))

from extractor.patterns import RE_REG, is_valid, normalize_reg  # noqa: E402
from preprocessing.cleaner import strip_comments                # noqa: E402

CATEGORIES = ("ips", "domains", "registry_keys")


def normalize(category: str, value: str) -> str:
    v = value.strip().strip("\"'`").strip()
    if category == "registry_keys":
        v = re.sub(r"\\\\+", r"\\", v)          # JSON-escaped "\\\\" -> "\\"
        m = RE_REG.fullmatch(v)
        return normalize_reg(m.group(1), m.group(2)) if m else v
    if category == "domains":
        return v.lower().rstrip(".")
    return v


def _token_in_code(value: str, code: str) -> bool:
    """Whole-token occurrence (not a substring of a longer token)."""
    return re.search(r"(?<![\w.\-\\])" + re.escape(value) + r"(?![\w\-\\]|\.\w)", code) is not None


def verify_llm_iocs(llm_iocs: Dict[str, List[str]], raw_code: str,
                    deterministic_iocs: Dict[str, Any]) -> Dict[str, Any]:
    det = {c: {normalize(c, v) for v in (deterministic_iocs.get(c) or [])} for c in CATEGORIES}
    code_nc = strip_comments(raw_code)

    verified = {c: [] for c in CATEGORIES}
    hallucinated = {c: [] for c in CATEGORIES}
    unverifiable = {c: [] for c in CATEGORIES}
    rejections, flags = [], []

    def reject(cat, item, reason, bucket):
        if item not in bucket[cat]:
            bucket[cat].append(item)
            rejections.append({"type": cat, "value": item, "reason": reason})
            flags.append(f"Hallucination Blocked: {cat[:-1].upper()} '{item}' — {reason}.")

    for cat in CATEGORIES:
        items = (llm_iocs or {}).get(cat, [])
        if not isinstance(items, list):
            continue
        for raw_item in items:
            if not isinstance(raw_item, str) or not raw_item.strip():
                continue
            item = normalize(cat, raw_item)
            if not is_valid(cat, item):
                reject(cat, item, "not a valid " + cat[:-1].replace("_", " "), hallucinated)
                continue
            if item in det[cat]:
                if item not in verified[cat]:
                    verified[cat].append(item)
                continue
            longer = [d for d in det[cat] if item in d]
            if longer:
                reject(cat, item, f"truncated/partial form of '{sorted(longer)[0]}'", hallucinated)
            elif _token_in_code(item, code_nc):
                # present in the code but not extracted (e.g. filtered as noise): human review
                if item not in unverifiable[cat]:
                    unverifiable[cat].append(item)
                    flags.append(f"Needs review: {cat[:-1].upper()} '{item}' is in the code "
                                 f"but was not retained by the extractor.")
            else:
                reject(cat, item, "absent from the code and from every decoded buffer", hallucinated)

    missed = {c: sorted(det[c] - set(verified[c])) for c in CATEGORIES}
    n_claims = sum(len(verified[c]) + len(hallucinated[c]) + len(unverifiable[c]) for c in CATEGORIES)
    return {
        "verified": verified,
        "hallucinated": hallucinated,
        "unverifiable": unverifiable,
        "rejections": rejections,
        "hallucination_flags": flags,
        "missed_by_llm": missed,
        "total_verified": sum(len(v) for v in verified.values()),
        "total_hallucinated": sum(len(v) for v in hallucinated.values()),
        "llm_precision": (sum(len(v) for v in verified.values()) / n_claims) if n_claims else None,
    }
