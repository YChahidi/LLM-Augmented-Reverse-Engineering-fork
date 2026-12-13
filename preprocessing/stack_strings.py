r"""
stack_strings.py — rebuild strings that malware assembles byte by byte on the stack.

Three shapes are recognised:

1. Indexed stores            buf[0] = 0x32;  buf[1] = '0';  buf[2] = 51;
2. Ghidra stack variables    local_28 = 0x2e333032;  local_24 = 0x31312e30;
   (name suffix = stack offset; several bytes per store at -O1/-O2)
3. angr stack variables      v0 = 0x2e333032;   // [bp-0x28]   (offset in the declaration comment)

For 2 and 3 the stores are sorted by stack address and concatenated in
little-endian order, which is how the bytes really sit in memory.
"""

import re
from typing import Dict, List, Tuple

from preprocessing import Candidate
from preprocessing.c_literals import char_value

VAL = r"(0x[0-9a-fA-F]+|\d+|'(?:[^'\\\n]|\\.){1,4}')"
RE_INDEXED = re.compile(r"\b(\w+)\s*\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]\s*=\s*(?:\(\w+\)\s*)?" + VAL + r"\s*;")
RE_GHIDRA = re.compile(r"\b((?:local|[a-z]*Stack)_([0-9a-fA-F]+))\s*=\s*(?:\(\w+\)\s*)?" + VAL + r"\s*;")
RE_ANGR_DECL = re.compile(r"^\s*([\w\s\*]+?)\s+(\w+)(\[\d+\])?;\s*//\s*\[bp-0x([0-9a-fA-F]+)\]", re.M)
RE_ASSIGN = re.compile(r"\b(\w+)\s*=\s*(?:\(\w+\)\s*)?" + VAL + r"\s*;")
RE_DECL_TYPE = re.compile(r"\b(undefined[1248]?|char|byte|short|ushort|int|uint|long|ulong|"
                          r"longlong|ulonglong|uint8_t|uint16_t|uint32_t|uint64_t|"
                          r"unsigned\s+(?:char|short|int|long(?:\s+long)?)|long\s+long)\s+(\w+)\s*;")
_TYPE_SIZE = {"undefined1": 1, "undefined": 1, "char": 1, "byte": 1, "uint8_t": 1, "unsigned char": 1,
              "undefined2": 2, "short": 2, "ushort": 2, "uint16_t": 2, "unsigned short": 2,
              "undefined4": 4, "int": 4, "uint": 4, "uint32_t": 4, "unsigned int": 4,
              "undefined8": 8, "long": 8, "ulong": 8, "longlong": 8, "ulonglong": 8, "uint64_t": 8,
              "unsigned long": 8, "unsigned long long": 8, "long long": 8}

MIN_LEN = 4


def _value(tok: str) -> int:
    if tok.startswith("'"):
        return char_value(tok[1:-1])
    return int(tok, 16) if tok.lower().startswith("0x") else int(tok)


def _printable_chunks(data: bytes) -> List[str]:
    out = []
    for part in data.split(b"\x00"):
        s = part.decode("latin-1")
        if len(s) >= MIN_LEN and all(32 <= ord(ch) < 127 for ch in s):
            out.append(s)
    return out


def _line(code: str, pos: int) -> int:
    return code.count("\n", 0, pos) + 1


def _indexed(code: str) -> List[Candidate]:
    bufs: Dict[str, Dict[int, Tuple[int, int]]] = {}
    for m in RE_INDEXED.finditer(code):
        idx = int(m.group(2), 0)
        val = _value(m.group(3)) & 0xFF
        bufs.setdefault(m.group(1), {}).setdefault(idx, (val, _line(code, m.start())))
    out = []
    for var, cells in bufs.items():
        top = max(cells)
        if top > 4096:
            continue
        data = bytes(cells.get(i, (0, 0))[0] for i in range(top + 1))
        first = min(l for _, l in cells.values())
        out += [Candidate(s, first, "stack", f"var={var}") for s in _printable_chunks(data)]
    return out


def _offset_stores(code: str, stores: List[Tuple[int, int, int, int, str]]) -> List[Candidate]:
    """stores: (offset, value, size_or_0, line, var). Higher offset = lower address."""
    if not stores:
        return []
    seen, uniq = set(), []
    for s in stores:
        if s[0] not in seen:
            seen.add(s[0])
            uniq.append(s)
    uniq.sort(key=lambda s: -s[0])
    out, run, run_line, run_var, prev_end = [], b"", 0, "", None
    for i, (off, val, size, line, var) in enumerate(uniq):
        if not size:   # infer from the gap to the next store, else from the constant width
            gap = off - uniq[i + 1][0] if i + 1 < len(uniq) else 0
            width = max(1, (val.bit_length() + 7) // 8)
            size = gap if 0 < gap <= 8 and gap >= width else (1 if width == 1 else 2 if width == 2 else 4 if width <= 4 else 8)
        chunk = (val & ((1 << (8 * size)) - 1)).to_bytes(size, "little")
        if prev_end is not None and off == prev_end:
            run += chunk
        else:
            out += [Candidate(s, run_line, "stack", f"var={run_var}") for s in _printable_chunks(run)]
            run, run_line, run_var = chunk, line, var
        prev_end = off - size
    out += [Candidate(s, run_line, "stack", f"var={run_var}") for s in _printable_chunks(run)]
    return out


def _ghidra(code: str) -> List[Candidate]:
    sizes = {name: _TYPE_SIZE.get(re.sub(r"\s+", " ", t), 0) for t, name in RE_DECL_TYPE.findall(code)}
    stores = [(int(m.group(2), 16), _value(m.group(3)), sizes.get(m.group(1), 0),
               _line(code, m.start()), m.group(1)) for m in RE_GHIDRA.finditer(code)]
    return _offset_stores(code, stores)


def _angr(raw_code: str, code: str) -> List[Candidate]:
    offs = {}
    for m in RE_ANGR_DECL.finditer(raw_code):
        if m.group(3):           # arrays are handled by the indexed pattern
            continue
        offs[m.group(2)] = (int(m.group(4), 16), _TYPE_SIZE.get(re.sub(r"\s+", " ", m.group(1).strip()), 0))
    stores = []
    for m in RE_ASSIGN.finditer(code):
        if m.group(1) in offs:
            off, size = offs[m.group(1)]
            stores.append((off, _value(m.group(2)), size, _line(code, m.start()), m.group(1)))
    return _offset_stores(code, stores)


RE_ANGR_ARRAY = re.compile(r"^\s*[\w\s\*]+?\s+(\w+)\[(\d+)\];\s*//\s*\[bp-0x([0-9a-fA-F]+)\]", re.M)
RE_STRCOPY = re.compile(r"\b(strcpy|strncpy|memcpy|lstrcpyA|wcscpy)\s*\(\s*&?(\w+)\s*,\s*\"((?:[^\"\\]|\\.)*)\""
                        r"(?:\s*,\s*(0x[0-9a-fA-F]+|\d+))?\s*\)")


def _copies(raw_code: str, code: str) -> List[Candidate]:
    """Decompilers sometimes fold a stack string into strcpy(buf, "...") but split it
    over two adjacent buffers (seen with angr: "...\\Winlogo" + "n\\Userinit").
    Place each copy at its stack offset and re-join contiguous buffers."""
    from preprocessing.c_literals import unescape
    offs = {m.group(1): int(m.group(3), 16) for m in RE_ANGR_ARRAY.finditer(raw_code)}
    stores = []
    for m in RE_STRCOPY.finditer(code):
        var = m.group(2)
        if var not in offs:
            continue
        data = unescape(m.group(3)).encode("latin-1")
        if m.group(1) in ("strcpy", "lstrcpyA", "wcscpy"):
            data += b"\x00"
        elif m.group(4):
            n = int(m.group(4), 0)
            data = (data + b"\x00" * n)[:n]
        stores.append((offs[var], data, _line(code, m.start()), var))
    if len(stores) < 2:
        return []
    stores.sort(key=lambda s: -s[0])
    out, run, run_line, run_var, prev_end = [], b"", 0, "", None
    for off, data, line, var in stores:
        if prev_end is not None and off == prev_end:
            run += data
        else:
            out += [Candidate(s, run_line, "stack", f"var={run_var}+") for s in _printable_chunks(run)]
            run, run_line, run_var = data, line, var
        prev_end = off - len(data)
    out += [Candidate(s, run_line, "stack", f"var={run_var}+") for s in _printable_chunks(run)]
    return out


def rebuild(code: str, raw_code: str = None) -> List[Candidate]:
    """code: comment-free code; raw_code: original (angr keeps offsets in comments)."""
    raw_code = raw_code if raw_code is not None else code
    return _indexed(code) + _ghidra(code) + _angr(raw_code, code) + _copies(raw_code, code)
