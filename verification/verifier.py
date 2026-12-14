"""
verification/verifier.py — Anti-Hallucination Verification Layer (v2)

Every IoC the LLM claims is checked against the deterministic extractor, which
already covers the raw literals AND the decoded buffers (Base64, XOR, stack
strings, data appendix). Rules, in order:

  1. normalisation  quotes/space stripped, JSON double backslashes collapsed,
                    domains lower-cased, registry roots shortened (HKEY_CURRENT_USER -> HKCU)
  2. format         the value must be, AS A WHOLE, a valid IoC of the claimed type
                    ("c2.evil.test" sent as an IP, or "ip" as a registry key -> rejected)
  3. provenance     the value must be EXACTLY
                      - one of the extractor's IoCs                      (source "engine"), or
                      - an IoC that a tool decoded from the LLM's own
                        decoding hypothesis (llm/tools.py)               (source "llm+tool"), or
                      - the concatenation of 2-4 literals of the code
                        (runtime strcat / sprintf)                       (source "llm, rebuilt from pieces")
                    A truncated or partial value (203.0.113.4 for 203.0.113.42) is
                    rejected and reported as such.

v1 used a substring test (`item in raw_code`), which accepted truncated IPs,
parent domains, IoCs mentioned only in comments and arbitrary words: an LLM
answer could inject a wrong IoC into the STIX bundle. The red-team suite
(tests/redteam/test_verifier_attacks.py) keeps these cases closed.

The LLM CAN add IoCs the extractor missed (that is the point of an LLM doing the
reverse engineering), but only through evidence a machine can re-check: a
confirmed decoding or pieces present in the code. Anything else is rejected.

verify_claims() does the same for the explanation itself (functions, line
ranges, APIs and behaviours the model talks about).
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
        # native NT form, as used by drivers / ntdll: \Registry\Machine\... = HKLM\...
        v = re.sub(r"^\\?Registry\\Machine\\", lambda m: "HKLM\\", v, flags=re.I)
        v = re.sub(r"^\\?Registry\\User\\", lambda m: "HKU\\", v, flags=re.I)
        m = RE_REG.fullmatch(v)
        return normalize_reg(m.group(1), m.group(2)) if m else v
    if category == "domains":
        return v.lower().rstrip(".")
    return v


def _token_in_code(value: str, code: str) -> bool:
    """Whole-token occurrence (not a substring of a longer token)."""
    return re.search(r"(?<![\w.\-\\])" + re.escape(value) + r"(?![\w\-\\]|\.\w)", code) is not None


def _pieces(raw_code: str) -> set:
    from preprocessing.c_literals import find_literals
    from preprocessing.data_appendix import MemoryMap, items
    out = {t for t, _ in find_literals(strip_comments(raw_code)) if t}
    mm = MemoryMap(raw_code)
    for base, buf in mm.sections.values():
        for _, kind, payload in items(bytes(buf), base):
            if kind != "utf16":
                out.add(payload.decode("latin-1"))
    return out


def _rebuilt_from_pieces(value: str, pieces: set, max_parts: int = 4):
    """value == p1 + p2 (+ p3 + p4), each p a whole literal / data string of the code.
    Returns the pieces used, or None."""
    if len(value) < 7:
        return None
    best = {0: (0, None, None)}                     # position -> (parts used, previous position, piece)
    for i in range(len(value)):
        if i not in best or best[i][0] >= max_parts:
            continue
        for p in pieces:
            if p and value.startswith(p, i) and len(p) < len(value):
                j = i + len(p)
                if j not in best or best[j][0] > best[i][0] + 1:
                    best[j] = (best[i][0] + 1, i, p)
    if len(value) not in best or best[len(value)][0] > max_parts:
        return None
    used, k = [], len(value)
    while k:
        _, prev, p = best[k]
        used.append(p)
        k = prev
    return used[::-1]


RE_TERNARY = re.compile(r'\?\s*L?"((?:[^"\\]|\\.)*)"\s*:\s*L?"((?:[^"\\]|\\.)*)"')


def conditional_literals(raw_code: str) -> set:
    """Literals that are one branch of a `cond ? "a" : "b"` expression: a value built
    from them exists only on some execution paths."""
    from preprocessing.c_literals import unescape
    out = set()
    for m in RE_TERNARY.finditer(strip_comments(raw_code)):
        out |= {unescape(m.group(1)), unescape(m.group(2))}
    return out


def verify_llm_iocs(llm_iocs: Dict[str, List[str]], raw_code: str,
                    deterministic_iocs: Dict[str, Any],
                    tool_iocs: Dict[str, Any] = None,
                    tool_possible: Dict[str, Any] = None) -> Dict[str, Any]:
    det = {c: {normalize(c, v) for v in (deterministic_iocs.get(c) or [])} for c in CATEGORIES}
    tool = {c: {normalize(c, v) for v in ((tool_iocs or {}).get(c) or [])} for c in CATEGORIES}
    t_possible = {c: {normalize(c, v) for v in ((tool_possible or {}).get(c) or [])} for c in CATEGORIES}
    code_nc = strip_comments(raw_code)
    pieces = None
    conditional = None
    provenance = {}

    verified = {c: [] for c in CATEGORIES}
    possible = {c: [] for c in CATEGORIES}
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
            if cat == "registry_keys":      # Windows registry paths are case-insensitive
                canon = {d.lower(): d for d in det[cat] | tool[cat]}
                item = canon.get(item.lower(), item)
            if not is_valid(cat, item):
                reject(cat, item, "not a valid " + cat[:-1].replace("_", " "), hallucinated)
                continue
            source = ("engine" if item in det[cat] else "llm+tool" if item in tool[cat] else None)
            if source is None:
                pieces = pieces if pieces is not None else _pieces(raw_code)
                used = _rebuilt_from_pieces(item, pieces)
                if used:
                    conditional = conditional if conditional is not None else conditional_literals(raw_code)
                    if any(u in conditional for u in used) or item in t_possible[cat]:
                        # e.g. strcat(ip, argc > 5 ? "10.9." : "203.0.") : real only on some paths
                        if item not in possible[cat]:
                            possible[cat].append(item)
                            flags.append(f"Possible value: {cat[:-1].upper()} '{item}' is built from "
                                         f"branch-dependent pieces {used}: depends on the execution path.")
                        continue
                    source = "llm, rebuilt from pieces"
            if source:
                if item not in verified[cat]:
                    verified[cat].append(item)
                    provenance[item] = source
                continue
            longer = [d for d in det[cat] | tool[cat] if item in d]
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
        "possible": possible,
        "provenance": provenance,
        "hallucinated": hallucinated,
        "unverifiable": unverifiable,
        "rejections": rejections,
        "hallucination_flags": flags,
        "missed_by_llm": missed,
        "total_verified": sum(len(v) for v in verified.values()),
        "total_hallucinated": sum(len(v) for v in hallucinated.values()),
        "llm_precision": (sum(len(v) for v in verified.values()) / n_claims) if n_claims else None,
    }


# ─────────────────────────────────────────────────────────────────────────────
# Claims about the code itself (the "logic" the model describes)
# ─────────────────────────────────────────────────────────────────────────────
# behaviour words -> evidence that must exist in the static analysis
BEHAVIOURS = [
    ("persistence", r"persist|autostart|run key|startup|winlogon|survive.{0,10}reboot",
     lambda e: bool(e["ids"] & {"T1547.001", "T1547.004"}) or bool(e["iocs"]["registry_keys"])),
    ("network / C2", r"\bc2\b|command.and.control|beacon|connect|exfiltrat|network|socket|server|http",
     lambda e: bool(e["ids"] & {"T1071", "T1071.001", "T1095"}) or bool(e["iocs"]["ips"] or e["iocs"]["domains"])),
    ("obfuscation / decoding", r"xor|base64|obfuscat|encod|decod|decrypt|stack string",
     lambda e: bool(e["ids"] & {"T1027", "T1140"}) or e["confirmed_decodings"] > 0
     or re.search(r"\^|b64|base64|alphabet", e["code"], re.I) is not None),
    ("encryption of files (ransomware)", r"ransom|encrypt(?:s|ing)? (?:the )?(?:user'?s? )?files",
     lambda e: re.search(r"Crypt\w+|AES|RC4|EVP_|ChaCha|FindFirstFile|readdir", e["code"]) is not None),
    ("process injection", r"inject|remote thread|hollow",
     lambda e: "T1055" in e["ids"]),
    ("keylogging", r"keylog|keystroke|GetAsyncKeyState|keyboard hook",
     lambda e: re.search(r"GetAsyncKeyState|SetWindowsHookEx|GetKeyState", e["code"]) is not None),
    ("command execution", r"execut\w* (?:a |the )?(?:shell|command)|spawn\w* (?:a )?shell|reverse shell",
     lambda e: "T1059" in e["ids"]),
]


def verify_claims(explanation: Dict[str, Any], raw_code: str, techniques: List[Dict[str, Any]],
                  iocs: Dict[str, List[str]], confirmed_decodings: int = 0) -> Dict[str, Any]:
    """Every checkable statement of the LLM explanation, with a status:
    supported | unsupported (not found / no evidence)."""
    from preprocessing.splitter import split_functions
    code = strip_comments(raw_code.split("/* ==== DATA APPENDIX")[0])
    funcs = {f.name: f for f in split_functions(code)}
    claims = []

    def add(kind, text, ok, why=""):
        claims.append({"kind": kind, "claim": text, "status": "supported" if ok else "unsupported", "why": why})

    for f in explanation.get("functions", []):
        name = f["name"]
        exists = name in funcs or re.search(r"\b" + re.escape(name) + r"\b", code) is not None
        add("function", name, exists, "" if exists else "no such function in the code")
        m = re.match(r"\s*(\d+)\s*[-–]\s*(\d+)", f.get("lines", ""))
        if exists and m and name in funcs:
            a, b = int(m.group(1)), int(m.group(2))
            fn = funcs[name]
            span = fn.end_line - fn.start_line
            ok = a <= fn.end_line and b >= fn.start_line and (b - a) <= 2 * span + 20
            add("lines", f"{name} lines {a}-{b}", ok,
                "" if ok else f"function is at lines {fn.start_line}-{fn.end_line}")
    for api in explanation.get("suspicious_apis", []):
        token = re.sub(r"\(.*", "", api).strip()
        ok = bool(token) and re.search(r"\b" + re.escape(token) + r"\b", code) is not None
        add("api", token, ok, "" if ok else "not called in the code")
    text = " ".join(explanation.get(k, "") for k in ("summary", "attack_logic"))
    ev = {"ids": {t["id"] for t in techniques}, "iocs": iocs, "code": code,
          "confirmed_decodings": confirmed_decodings}
    for name, pattern, check in BEHAVIOURS:
        if re.search(pattern, text, re.I):
            ok = check(ev)
            add("behaviour", name, ok, "" if ok else "claimed, but no static evidence for it")
    n = len(claims)
    bad = [c for c in claims if c["status"] == "unsupported"]
    return {"claims": claims, "n_claims": n, "n_unsupported": len(bad),
            "unsupported_rate": round(len(bad) / n, 3) if n else None}
