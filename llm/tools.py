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
    """'g_404010', '&DAT_00404010', 'data_404010', '0x404010', '4202500' -> 0x404010.
    Tolerant to a slip seen in run v5: a decimal address written with a 0x prefix
    ('0x4202500' for 4202500 = 0x402004) is retried as decimal."""
    if ref is None:
        return None
    if isinstance(ref, int):
        return ref if mm.contains(ref) else None
    s = str(ref)
    for m in RE_ADDR_SYMBOL.finditer(s):
        a = int(m.group(1), 16)
        if mm.contains(a):
            return a
        if m.group(1).isdigit() and mm.contains(int(m.group(1))):
            return int(m.group(1))
    for m in RE_DEC_ADDR.finditer(s):
        a = int(m.group(1))
        if mm.contains(a):
            return a
    return None


def deref(addr: int, mm: MemoryMap) -> Optional[int]:
    """If `addr` holds a pointer into the data sections (e.g. `char *alphabet = "..."`, the
    code names the pointer variable, not the table), return the address it points to."""
    for size in (8, 4):
        raw = mm.read(addr, size)
        if raw and len(raw) == size:
            target = int.from_bytes(raw, "little")
            if target != addr and mm.contains(target):
                return target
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
            key = mm.read(a, _to_int(h.get("key_length")))
            p = deref(a, mm)
            if p is not None and (not key or _printable_ratio(key) < 0.5):
                key = mm.read(p, _to_int(h.get("key_length")))
            return key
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


def _alphabet_tables(code: str, mm: MemoryMap) -> List[str]:
    """64-character strings of 64 distinct printable characters present in the binary:
    candidate custom Base64 alphabets."""
    found = []
    texts = [t for t, _ in find_literals(strip_comments(code.split("/* ==== DATA APPENDIX")[0]))]
    for _, (base, buf) in mm.sections.items():
        texts += [p.decode("latin-1") for _, k, p in items(bytes(buf), base) if k != "utf16"]
    for t in texts:
        for i in range(0, max(1, len(t) - 63)):
            w = t[i:i + 64]
            if len(w) == 64 and len(set(w)) == 64 and all(32 < ord(c) < 127 for c in w) and w not in found:
                found.append(w)
    return found


def _alphabet(h: Dict, mm: MemoryMap, code: str = "") -> (Optional[str], str):
    """Custom Base64 alphabet from the hypothesis, tolerant to what 7B models actually do:
    alphabet written in the `key` field, a character dropped or added while copying it.
    A near-miss is resolved to the real 64-character table present in the binary."""
    given = None
    if h.get("alphabet_ref") is not None:
        a = resolve_address(h["alphabet_ref"], mm)
        if a is not None:
            given = (mm.read(a) or b"").decode("latin-1")
            p = deref(a, mm)
            if p is not None and len(given) < 48:          # the ref named a pointer to the table
                given = (mm.read(p) or b"").decode("latin-1")
    if not given and h.get("alphabet"):
        lit = _literal(h["alphabet"])
        given = lit.decode("latin-1") if lit else str(h["alphabet"])
    if not given and isinstance(h.get("key"), str) and len(_literal(h["key"]) or h["key"]) >= 48:
        k = h["key"]
        given = (_literal(k) or k.encode()).decode("latin-1")          # alphabet put in "key"
    if given and len(given) == 64 and len(set(given)) == 64:
        return given, ""
    tables = _alphabet_tables(code, mm) if code else []
    if given:
        def common_prefix(a, b):
            n = 0
            while n < min(len(a), len(b)) and a[n] == b[n]:
                n += 1
            return n
        best = max(tables, key=lambda t: common_prefix(t, given), default=None)
        if best and common_prefix(best, given) >= 32:
            return best, f"alphabet given with {len(given)} characters, matched to the 64-character table in the binary"
        if len(given) >= 48:
            return given, ""
        # the given reference does not lead to a table at all: use the binary's only custom table
    custom = [t for t in tables if t != STD_B64]
    if len(custom) == 1:
        return custom[0], "alphabet located automatically: the only non-standard 64-character table in the binary"
    if len(tables) == 1:
        return tables[0], "alphabet located automatically: the only 64-character table in the binary"
    return None, ""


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
    alphabet, alpha_note = _alphabet(h, mm, code)
    if method == "base64_custom" and len(str(h.get("key") or "")) >= 48:
        key = None                                                      # it was the alphabet, not a key
    if method in ("xor", "base64_xor") and not key:
        res["reason"] = "no usable key (give `key` or `key_ref`)"
        if h.get("key_ref") is not None:
            res["reason"] += (f" — key_ref {h['key_ref']!r} is not an address of the binary's data: a constant "
                              "in the code is decimal unless written 0x... (4235264 = 0x40a000); give the address "
                              "where the key bytes are stored")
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
                                                       not data else "") + (f"; {alpha_note}" if alpha_note else "")
    else:
        res["reason"] = ("target not found in the binary" if data is None and not tried_auto else
                         "applying this method/key gives unreadable bytes: hypothesis wrong")
        res["hint"] = _diagnose(method, data, alphabet, code, mm)
        if res["hint"]:
            res["reason"] += " — " + res["hint"]
    return res


def _diagnose(method: str, data: Optional[bytes], alphabet: Optional[str], code: str = "",
              mm: MemoryMap = None) -> str:
    """Why a hypothesis failed, in terms a reverse engineer can act on (sent back to the
    model in the correction round). Says WHAT is wrong, never the answer itself."""
    if not data:
        return "the buffer was not found: give its symbol/address as written in the code, or the quoted literal"
    text = data.decode("latin-1").strip().rstrip("=")
    if method in ("base64", "base64_custom", "base64_xor"):
        chars = set(text)
        if method == "base64" and not chars <= set(STD_B64):
            return "the string uses characters outside the standard Base64 alphabet: custom alphabet?"
        raw = _b64(data, alphabet if method == "base64_custom" and alphabet else STD_B64)
        custom_tables = [t for t in (_alphabet_tables(code, mm) if code and mm else []) if t != STD_B64]
        if method in ("base64", "base64_xor") and custom_tables:
            return ("the binary contains a 64-character table that is not the standard Base64 alphabet: "
                    "custom alphabet? (method base64_custom with alphabet_ref = the table's address)")
        if raw is not None and _printable_ratio(raw) < 0.9:
            return ("the Base64 decoding itself is valid but its output is binary, not text: there is "
                    "probably a second layer applied after decoding (look at what the loop does to each "
                    "decoded byte; method base64_xor)")
    if method == "xor":
        return ("check where the key comes from (constant, key_ref + key_length for a key read from "
                "memory, index modulo n for a multi-byte key) and the number of bytes processed")
    return ""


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
