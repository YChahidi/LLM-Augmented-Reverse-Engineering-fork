"""
extractor.py  —  Deterministic IoC Extractor (v2)
Sujet 2.2 : LLM-Augmented Reverse Engineering

Input : decompiled pseudo-C (Ghidra / angr), optionally followed by the data
        appendix produced by the decompile step (see preprocessing/data_appendix.py).
Output: IPs, domains and registry keys, each with its evidence (line, function,
        recovery method) and the list of discarded candidates with the reason.

Recovery methods (obfuscation levels in scope):
  plain    string literal (escape sequences decoded, adjacent literals concatenated)
  label    Ghidra string label  s_c2.evil.com_00402010
  base64   Base64 literal decoding (and base64_xor: Base64 whose output is XOR-encoded)
  xor      single-byte XOR, all 255 keys, on any byte array
  stack    stack strings (indexed stores, Ghidra local_XX, angr [bp-0xNN])
  int_ip   IPv4 written as a 32-bit constant (s_addr / htonl)
  reg_api  RegOpenKeyEx/RegCreateKeyEx(HKEY, "subkey") reconstruction
  concat   strcpy/strcat chains of literals; with a `cond ? "a" : "b"` piece the values are
           reported under "possible" (they exist only on some execution paths)
  data*    same methods applied to the data appendix (data, data_xor, data_base64)

Backward compatible: extract(path) / extract_from_code(code) still return
{"ips": [...], "domains": [...], "registry_keys": [...]}.
"""

import json
import re
import sys
from pathlib import Path
from typing import Dict, List

_ROOT = Path(__file__).resolve().parent.parent
if str(_ROOT) not in sys.path:
    sys.path.insert(0, str(_ROOT))

from preprocessing import Candidate                                  # noqa: E402
from preprocessing.cleaner import strip_comments                     # noqa: E402
from preprocessing.c_literals import find_literals, unescape         # noqa: E402
from preprocessing.splitter import split_functions, function_at      # noqa: E402
from preprocessing import stack_strings, decoders, concat_paths      # noqa: E402
from preprocessing.data_appendix import appendix_line, MemoryMap     # noqa: E402
from extractor.patterns import FINDERS, HKEY_CONSTANTS, has_ioc, is_natural_text, looks_like_encoded_ioc  # noqa: E402

IOC_TYPES = ("ips", "domains", "registry_keys")
RE_GHIDRA_LABEL = re.compile(r"\bs_([A-Za-z0-9_.\-]{4,}?)_[0-9a-fA-F]{6,16}\b")
RE_REG_API = re.compile(
    r"\bReg(?:Open|Create)Key(?:Ex)?[AW]?\s*\(\s*(?:\(\w+\)\s*)?"
    r"(HKEY_\w+|0x(?:ffffffff)?8000000[0-5]|-0x7ffffff[a-f0-9])\s*,\s*(?:L|u)?\"((?:[^\"\\]|\\.)*)\"")


def _hkey(tok: str) -> str:
    if tok.startswith("HKEY_"):
        return tok
    v = int(tok, 16) & 0xFFFFFFFF if not tok.startswith("-") else (-int(tok[1:], 16)) & 0xFFFFFFFF
    return HKEY_CONSTANTS.get(v, "")


def _candidates(code: str, raw: str) -> List[Candidate]:
    cands: List[Candidate] = []
    funcs = split_functions(code)
    lines, raw_lines = code.split("\n"), raw.split("\n")

    # 1. literals (plain + concatenated), then Base64 on each literal
    for text, line in find_literals(code):
        cands.append(Candidate(text, line, "plain"))
        cands += decoders.decode_base64(text, line, looks_like_encoded_ioc)
        # XOR output is often printable (key 0x42 maps digits to letters): a literal
        # with no IoC of its own is also tried as an encoded buffer
        if len(text) >= 6 and not has_ioc(text) and not is_natural_text(text):
            raw_bytes = text.encode("latin-1", "ignore")
            cands += decoders.xor_candidates(raw_bytes, line, looks_like_encoded_ioc)
    # 2. Ghidra string labels: s_c2.evil.com_00402010  ('_' stands for any non-identifier char)
    for m in RE_GHIDRA_LABEL.finditer(code):
        cands.append(Candidate(m.group(1), code.count("\n", 0, m.start()) + 1, "label"))
    # 3. byte arrays: raw text + XOR brute force
    for data, line in decoders.parse_byte_arrays(code):
        cands += decoders.raw_candidates(data, line, "array")
        cands += decoders.xor_candidates(data, line, looks_like_encoded_ioc)
    # 4. stack strings, function by function (stack offsets are per function)
    mem = MemoryMap(raw)
    for f in funcs:
        body = "\n".join(lines[f.start_line - 1:f.end_line])
        raw_body = "\n".join(raw_lines[f.start_line - 1:f.end_line])
        for c in stack_strings.rebuild(body, raw_body, mem):
            c.line += f.start_line - 1
            cands.append(c)
            cands += decoders.xor_candidates(c.text.encode("latin-1"), c.line, looks_like_encoded_ioc, "stack_xor")
    # 4b. strings assembled at runtime from literal pieces (strcat chains, -O2 stpcpy chains)
    for f in funcs:
        body = "\n".join(lines[f.start_line - 1:f.end_line])
        for c in concat_paths.rebuild(body):
            c.line += f.start_line - 1
            cands.append(c)
    # 5. integer-encoded IPs
    cands += decoders.int_ip_candidates(code)
    # 6. registry key rebuilt from the API calls:
    #    RegOpenKeyExA(0xffffffff80000001, "Software\\...\\Run", 0, KEY_SET_VALUE, &v0);
    #    RegSetValueExA(v0, "SvcHost32", ...)      ->  HKCU\Software\...\Run\SvcHost32
    for m in RE_REG_API.finditer(code):
        root = _hkey(m.group(1))
        if not root:
            continue
        key, line = f"{root}\\{unescape(m.group(2))}", code.count("\n", 0, m.start()) + 1
        cands.append(Candidate(key, line, "reg_api"))
        call_end = code.find(";", m.end())
        # out-handle: `&v0` (angr, -O0) or an array that decays to a pointer, used as
        # `local_10[0]` afterwards (Ghidra -O2: HKEY local_10 [2]; RegOpenKeyExA(..., local_10);)
        h = re.search(r"(?:&\s*)?(\w+)\s*\)\s*$", code[m.end():call_end])
        if h:
            window = code[call_end:call_end + 1500]
            for v in re.finditer(r"\bReg(?:SetValue|SetKeyValue)\w*\s*\(\s*\*?\s*" + re.escape(h.group(1)) +
                                 r"(?:\s*\[\s*0\s*\])?\s*,\s*(?:L|u)?\"((?:[^\"\\]|\\.)*)\"", window):
                cands.append(Candidate(f"{key}\\{unescape(v.group(1))}",
                                       code.count("\n", 0, call_end + v.start()) + 1, "reg_api",
                                       "key + value name"))

    # provenance: function + "data*" for anything coming from the data appendix
    app = appendix_line(raw)
    for c in cands:
        c.function = function_at(funcs, c.line)
        if app and c.line > app:
            c.method = "data" if c.method in ("plain", "array") else f"data_{c.method}"
            c.function = "<data section>"
    return cands


def extract_detailed(code: str) -> Dict:
    raw = code
    clean = strip_comments(code)
    iocs = {t: {} for t in IOC_TYPES}
    discarded = []
    cands = _candidates(clean, raw)
    decoded = {}
    for c in cands:   # strings that were NOT readable as-is: what the analyst would have to decode
        if c.method not in ("plain", "data", "label", "array", "data_array"):
            decoded.setdefault((c.text, c.method, c.detail), c.as_dict() | {"text": c.text})
    for c in cands:
        for ioc_type, finder in FINDERS.items():
            for value, reason in finder(c.text):
                if reason:
                    discarded.append({"value": value, "type": ioc_type, "reason": reason, **c.as_dict()})
                    continue
                ev = iocs[ioc_type].setdefault(value, [])
                e = c.as_dict()
                if e not in ev:
                    ev.append(e)
    # a key that is the beginning of a longer key is either the parent opened by the
    # API call or a fragment of a buffer the decompiler split: keep the longest one
    regs = iocs["registry_keys"]
    for k in list(regs):
        def covers(o):
            if len(o) <= len(k) or not o.lower().startswith(k.lower()):
                return False
            merged = any(e["detail"].endswith("+") for e in regs[o])   # rebuilt from split buffers
            # a raw .rodata string that the compiler cut in the middle of the key (Ghidra -O2
            # copies it into stack slots 8 bytes at a time): a fragment of the rebuilt key
            fragment = all(e["method"] == "data" for e in regs[k]) and \
                any(e["method"].endswith("stack") for e in regs[o])
            return o[len(k)] == "\\" or merged or fragment
        if any(covers(o) for o in regs):
            discarded.append({"value": k, "type": "registry_keys", "reason": "prefix of a longer key",
                              **regs[k][0]})
            del regs[k]
    # values that exist only on some execution paths (every piece of evidence is a
    # branch-dependent concatenation) are POSSIBLE, kept apart from confirmed IoCs
    possible = {t: {} for t in IOC_TYPES}
    for t in IOC_TYPES:
        for v in list(iocs[t]):
            if all(e["method"] == "concat_branch" for e in iocs[t][v]):
                possible[t][v] = iocs[t].pop(v)
    return {
        "iocs": {t: [{"value": v, "evidence": sorted(ev, key=lambda e: e["line"])}
                     for v, ev in sorted(iocs[t].items())] for t in IOC_TYPES},
        "possible": {t: [{"value": v, "evidence": ev} for v, ev in sorted(possible[t].items())]
                     for t in IOC_TYPES},
        "decoded_strings": sorted(decoded.values(), key=lambda d: d["line"]),
        "discarded": sorted({(d["type"], d["value"], d["reason"]): d for d in discarded}.values(),
                            key=lambda d: (d["type"], d["value"])),
    }


def extract_from_code(code: str) -> dict:
    det = extract_detailed(code)
    return {t: [i["value"] for i in det["iocs"][t]] for t in IOC_TYPES}


def extract(filepath: str) -> dict:
    return extract_from_code(Path(filepath).read_text(encoding="utf-8", errors="ignore"))


def extract_file_detailed(filepath: str) -> dict:
    return extract_detailed(Path(filepath).read_text(encoding="utf-8", errors="ignore"))


# ─────────────────────────────────────────────────────────────────────────────
# CLI
# ─────────────────────────────────────────────────────────────────────────────

if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Usage: python extractor/extractor.py [--detail] <file.c> [file2.c ...]")
        sys.exit(1)
    detail = "--detail" in sys.argv
    for path in [a for a in sys.argv[1:] if a != "--detail"]:
        print(f"\n{'=' * 60}\n  FILE : {path}\n{'=' * 60}")
        print(json.dumps(extract_file_detailed(path) if detail else extract(path), indent=2))
