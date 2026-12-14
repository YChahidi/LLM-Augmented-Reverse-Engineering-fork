"""
llm/tools.py — the reverse engineer's instruments, driven by the LLM.

The LLM reads the code and states HOW a buffer is obfuscated ("XOR with the
byte 0x2e, 12 bytes at g_404010", "Base64 with the alphabet stored at
0x402020"...). It does not compute the result itself: these tools apply what
it understood to the real bytes of the binary (memory map rebuilt from the
data appendix) and report what comes out.

    hypothesis (from the LLM)  ->  apply_hypothesis()  ->  decoded text + IoCs found
                                                          (confirmed / rejected + reason)

A hypothesis is therefore checkable: a wrong key or a wrong method produces
garbage, which the tool reports instead of letting the model's guess through.
"""

import base64
import binascii
import re
from typing import Dict, List, Optional

from extractor.patterns import FINDERS, looks_like_encoded_ioc
from preprocessing.c_literals import find_literals, unescape
from preprocessing.data_appendix import MemoryMap, items
from preprocessing.cleaner import strip_comments
from preprocessing.splitter import split_functions
from preprocessing import stack_strings

STD_B64 = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"
METHODS = ("xor", "base64", "base64_custom", "base64_xor", "stack_string", "concat", "none")

RE_ADDR_SYMBOL = re.compile(r"(?:\b(?:g|DAT|PTR|data|s_\w*?|u_\w*?)_|\b0x)([0-9a-fA-F]{5,16})\b")
RE_DEC_ADDR = re.compile(r"\b(\d{7,10})\b")


# ─────────────────────────────────────────────────────────────────────────────
# helpers
# ─────────────────────────────────────────────────────────────────────────────
def _printable_ratio(b: bytes) -> float:
    return sum(32 <= x < 127 for x in b) / len(b) if b else 0.0


def _to_int(v) -> Optional[int]:
    if v is None or v == "":
        return None
    if isinstance(v, int):
        return v
    s = str(v).strip().lower()
    try:
        return int(s, 16) if s.startswith("0x") else int(s)
    except ValueError:
        return None


def resolve_address(ref, mm: MemoryMap) -> Optional[int]:
    """'g_404010', '&DAT_00404010', 'data_404010', '0x404010', '4202500' -> 0x404010."""
    if ref is None:
        return None
    if isinstance(ref, int):
        return ref if mm.contains(ref) else None
    s = str(ref)
    for m in RE_ADDR_SYMBOL.finditer(s):
        a = int(m.group(1), 16)
        if mm.contains(a):
            return a
    for m in RE_DEC_ADDR.finditer(s):
        a = int(m.group(1))
        if mm.contains(a):
            return a
    return None


def _literal(ref) -> Optional[bytes]:
    if ref is None:
        return None
    s = str(ref).strip()
    m = re.fullmatch(r'L?"((?:[^"\\]|\\.)*)"', s)
    if m:
        return unescape(m.group(1)).encode("latin-1", "ignore")
    return None


def _key_bytes(h: Dict, mm: MemoryMap) -> Optional[bytes]:
    if h.get("key_ref") is not None:
        a = resolve_address(h["key_ref"], mm)
        if a is not None:
            return mm.read(a, _to_int(h.get("key_length")))
    k = h.get("key")
    if k is None or k == "":
        return None
    if isinstance(k, int):
        return bytes([k & 0xFF])
    s = str(k).strip()
    lit = _literal(s)
    if lit:
        return lit
    if re.fullmatch(r"0x[0-9a-fA-F]{1,2}", s) or re.fullmatch(r"\d{1,3}", s):
        return bytes([_to_int(s) & 0xFF])
    if re.fullmatch(r"(?:0x)?(?:[0-9a-fA-F]{2}){2,}", s):           # hex byte string "6b3379"
        return bytes.fromhex(s[2:] if s.startswith("0x") else s)
    if re.fullmatch(r"(?:0x[0-9a-fA-F]{2}[ ,]*){2,}", s):           # "0x6b, 0x33, 0x79"
        return bytes(int(x, 16) for x in re.findall(r"0x([0-9a-fA-F]{2})", s))
    return s.encode("latin-1", "ignore")                            # plain text key "k3y"


def _alphabet(h: Dict, mm: MemoryMap) -> Optional[str]:
    if h.get("alphabet_ref") is not None:
        a = resolve_address(h["alphabet_ref"], mm)
        if a is not None:
            return (mm.read(a) or b"").decode("latin-1")
    al = h.get("alphabet")
    if al:
        lit = _literal(al)
        return lit.decode("latin-1") if lit else str(al)
    return None


def _b64(data: bytes, alphabet: str = STD_B64) -> Optional[bytes]:
    s = data.decode("latin-1").strip().rstrip("=")
    if len(alphabet) != 64:
        return None
    try:
        s = s.translate(str.maketrans(alphabet, STD_B64))
        return base64.b64decode(s + "=" * (-len(s) % 4), validate=True)
    except (binascii.Error, ValueError):
        return None


def _iocs(text: str) -> Dict[str, List[str]]:
    out = {}
    for t, f in FINDERS.items():
        vals = sorted({v for v, r in f(text) if r is None})
        if vals:
            out[t] = vals
    return out


# ─────────────────────────────────────────────────────────────────────────────
# target resolution
# ─────────────────────────────────────────────────────────────────────────────
def _target_bytes(h: Dict, code: str, mm: MemoryMap) -> (Optional[bytes], str):
    tgt = h.get("target")
    lit = _literal(tgt)
    if lit is not None:
        return lit, "literal"
    length = _to_int(h.get("length"))
    a = resolve_address(tgt, mm)
    if a is not None:
        return mm.read(a, length), f"data @0x{a:x}" + (f" ({length} bytes)" if length else "")
    # bare base64-looking text given without quotes
    if tgt and re.fullmatch(r"[A-Za-z0-9+/\-_]{8,}={0,2}", str(tgt)) and f'"{tgt}"' in code:
        return str(tgt).encode(), "literal"
    return None, "unresolved target"


def _candidate_buffers(code: str, mm: MemoryMap) -> List[bytes]:
    """Every data item and string literal: used when the LLM got the method and the
    key right but named the buffer imprecisely."""
    bufs = []
    for _, (base, buf) in mm.sections.items():
        for _, kind, payload in items(bytes(buf), base):
            if kind != "utf16":
                bufs.append(payload)
    for text, _ in find_literals(strip_comments(code.split("/* ==== DATA APPENDIX")[0])):
        bufs.append(text.encode("latin-1", "ignore"))
    return bufs


def _decode(method: str, data: bytes, key: Optional[bytes], alphabet: Optional[str]) -> Optional[bytes]:
    if method == "xor":
        if not key:
            return None
        return bytes(b ^ key[i % len(key)] for i, b in enumerate(data))
    if method == "base64":
        return _b64(data)
    if method == "base64_custom":
        return _b64(data, alphabet or "")
    if method == "base64_xor":
        raw = _b64(data, alphabet or STD_B64)
        if raw is None or not key:
            return None
        return bytes(b ^ key[i % len(key)] for i, b in enumerate(raw))
    if method in ("none", "concat"):
        return data
    return None


# ─────────────────────────────────────────────────────────────────────────────
# public API
# ─────────────────────────────────────────────────────────────────────────────
def apply_hypothesis(h: Dict, code: str, mm: MemoryMap = None) -> Dict:
    mm = mm or MemoryMap(code)
    method = str(h.get("method", "")).lower().replace("-", "_").replace(" ", "_")
    method = {"stack": "stack_string", "stackstring": "stack_string", "b64": "base64",
              "base64custom": "base64_custom", "custom_base64": "base64_custom",
              "rolling_xor": "xor", "xor_multi": "xor", "multi_xor": "xor"}.get(method, method)
    res = {"hypothesis": h, "method": method, "status": "rejected", "reason": "", "decoded": [], "iocs": {}}
    if method not in METHODS:
        res["reason"] = f"unknown method '{h.get('method')}'"
        return res

    if method == "stack_string":
        name = h.get("function")
        funcs = {f.name: f for f in split_functions(strip_comments(code))}
        raw_lines = code.split("\n")
        f = funcs.get(name)
        if not f:
            res["reason"] = f"function '{name}' not found"
            return res
        body_raw = "\n".join(raw_lines[f.start_line - 1:f.end_line])
        texts = [c.text for c in stack_strings.rebuild(strip_comments(body_raw), body_raw)]
        if not texts:
            res["reason"] = "no stack string could be rebuilt in that function"
            return res
        res.update(status="confirmed", decoded=texts, source=f"stack of {name}")
        for t in texts:
            for k, v in _iocs(t).items():
                res["iocs"].setdefault(k, []).extend(x for x in v if x not in res["iocs"].get(k, []))
        return res

    if method == "concat":
        # pieces given as literals ("203.0." + "113.73") or addresses; each must exist in the code
        tgt = str(h.get("target") or "")
        parts = [unescape(x).encode("latin-1", "ignore") for x in re.findall(r'"((?:[^"\\]|\\.)*)"', tgt)]
        for ref in re.split(r"[+,]", tgt):
            a = resolve_address(ref, mm) if '"' not in ref else None
            if a is not None:
                parts.append(mm.read(a) or b"")
        known = {t.encode("latin-1", "ignore") for t, _ in find_literals(strip_comments(code))} | \
            {p for _, (b, buf) in mm.sections.items() for _, k, p in items(bytes(buf), b)}
        missing = [x.decode("latin-1") for x in parts if x not in known]
        if len(parts) < 2 or missing:
            res["reason"] = ("give at least two pieces" if len(parts) < 2 else
                             f"piece(s) not found in the code: {missing}")
            return res
        joined = b"".join(parts).decode("latin-1")
        from verification.verifier import conditional_literals
        cond = conditional_literals(code)
        if any(x.decode("latin-1") in cond for x in parts):
            res.update(status="possible", decoded=[joined], possible_iocs=_iocs(joined),
                       reason="pieces exist but come from a conditional expression: the value depends "
                              "on the execution path")
            return res
        res.update(status="confirmed", decoded=[joined], reason="pieces found in the code and joined",
                   iocs=_iocs(joined))
        return res

    key = _key_bytes(h, mm)
    alphabet = _alphabet(h, mm)
    if method in ("xor", "base64_xor") and not key:
        res["reason"] = "no usable key (give `key` or `key_ref`)"
        return res
    if method == "base64_custom" and (not alphabet or len(alphabet) != 64):
        res["reason"] = f"custom alphabet must be 64 characters (got {len(alphabet or '')})"
        return res

    data, where = _target_bytes(h, code, mm)
    tried_auto = False
    outputs = []
    if data:
        out = _decode(method, data, key, alphabet)
        if out is not None:
            outputs.append((where, out))
    if not outputs or not any(_iocs(o.split(b"\x00")[0].decode("latin-1")) for _, o in outputs):
        # the method/key may be right with an imprecise target: try every buffer
        tried_auto = True
        for buf in _candidate_buffers(code, mm):
            out = _decode(method, buf, key, alphabet)
            if out:
                txt = out.split(b"\x00")[0].decode("latin-1")
                if looks_like_encoded_ioc(txt):
                    outputs.append(("auto: buffer matching the method/key", out))

    if outputs:
        res["preview"] = outputs[0][1][:40].decode("latin-1").encode("unicode_escape").decode()
    for where_, out in outputs:
        txt = out.rstrip(b"\x00").split(b"\x00")[0].decode("latin-1")
        if len(txt) >= 4 and _printable_ratio(txt.encode("latin-1")) >= 0.9 and txt not in res["decoded"]:
            res["decoded"].append(txt)
            res.setdefault("sources", []).append(where_)
            for k, v in _iocs(txt).items():
                res["iocs"].setdefault(k, [])
                res["iocs"][k] += [x for x in v if x not in res["iocs"][k]]
    if res["decoded"]:
        res["status"] = "confirmed"
        res["reason"] = "decoded to readable text" + (" (buffer located automatically)" if tried_auto and
                                                       not data else "")
    else:
        res["reason"] = ("target not found in the binary" if data is None and not tried_auto else
                         "applying this method/key gives unreadable bytes: hypothesis wrong")
    return res


def run_tools(hypotheses: List[Dict], code: str) -> List[Dict]:
    mm = MemoryMap(code)
    return [apply_hypothesis(h, code, mm) for h in hypotheses if isinstance(h, dict)][:20]


def referenced_data_listing(code_for_llm: str, full_code: str, max_items: int = 40) -> str:
    """Hex + ASCII dump of every data address the shown code refers to: what an
    analyst would look at in the decompiler's data view."""
    mm = MemoryMap(full_code)
    seen, out = set(), []
    for m in list(RE_ADDR_SYMBOL.finditer(code_for_llm)) + list(RE_DEC_ADDR.finditer(code_for_llm)):
        tok = m.group(1)
        a = int(tok, 16) if m.re is RE_ADDR_SYMBOL else int(tok)
        if a in seen or not mm.contains(a):
            continue
        seen.add(a)
        raw = mm.read(a, 64) or b""
        end = raw.find(b"\x00\x00")
        raw = raw[:end + 1] if end >= 0 else raw
        if not raw.strip(b"\x00"):
            continue
        hexs = " ".join(f"{b:02x}" for b in raw)
        asc = "".join(chr(b) if 32 <= b < 127 else "." for b in raw)
        out.append(f"0x{a:x}: {hexs}   |{asc}|")
        if len(out) >= max_items:
            break
    return "\n".join(out)
