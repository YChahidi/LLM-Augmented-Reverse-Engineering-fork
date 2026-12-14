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


# Ghidra -O2 copies parts of a constant string into stack slots with 8-byte loads from .rodata:
#   local_38 = DAT_00102078;  local_28 = _DAT_00102080;  uStack_20 = _UNK_00102088;
RE_GHIDRA_LOAD = re.compile(r"\b((?:local|[a-z]*Stack)_([0-9a-fA-F]+))\s*=\s*(?:\(\w+\)\s*)?"
                            r"_*(?:DAT|UNK)_([0-9a-fA-F]+)\s*;")
# ... or with a slice of a string label:  local_88 = (char  [8])s_198_51_1_00102030._0_8_;
RE_GHIDRA_SLICE = re.compile(r"\b((?:local|[a-z]*Stack)_([0-9a-fA-F]+))\s*=\s*(?:\([\w\s\[\]\*]+\)\s*)?"
                             r"\w*?_([0-9a-fA-F]{6,16})\._(\d+)_(\d+)_\s*;")


def _ghidra(code: str, mem=None) -> List[Candidate]:
    sizes = {name: _TYPE_SIZE.get(re.sub(r"\s+", " ", t), 0) for t, name in RE_DECL_TYPE.findall(code)}
    stores = [(int(m.group(2), 16), _value(m.group(3)), sizes.get(m.group(1), 0),
               _line(code, m.start()), m.group(1)) for m in RE_GHIDRA.finditer(code)]
    if mem is not None:
        for m in RE_GHIDRA_LOAD.finditer(code):
            size = sizes.get(m.group(1), 0) or 8
            raw = mem.read(int(m.group(3), 16), size)
            if raw and len(raw) == size:
                stores.append((int(m.group(2), 16), int.from_bytes(raw, "little"), size,
                               _line(code, m.start()), m.group(1)))
        for m in RE_GHIDRA_SLICE.finditer(code):
            off, size = int(m.group(4)), int(m.group(5))
            raw = mem.read(int(m.group(3), 16) + off, size)
            if raw and len(raw) == size:
                stores.append((int(m.group(2), 16), int.from_bytes(raw, "little"), size,
                               _line(code, m.start()), m.group(1)))
    return _offset_stores(code, stores)


RE_STRCOPY = re.compile(r"\b(strcpy|strncpy|memcpy|lstrcpyA|wcscpy)\s*\(\s*&?(\w+)\s*,\s*\"((?:[^\"\\]|\\.)*)\""
                        r"(?:\s*,\s*(0x[0-9a-fA-F]+|\d+))?\s*\)")


def _angr(raw_code: str, code: str) -> List[Candidate]:
    """angr: variables carry their stack offset in a declaration comment
    (`char v1[13];  // [bp-0x35]`). One memory map of the frame is built from
    (a) scalar stores   v2 = 55;
    (b) string copies   strncpy(v4, "HKLM\\Software\\Mi", 16);
    and contiguous bytes are re-joined. At -O2 gcc splits a stack string into
    copies of 4/8/16 bytes plus scalar stores; at -O0 angr may split one buffer
    into two variables ("...\\Winlogo" + "n\\Userinit")."""
    from preprocessing.c_literals import unescape
    decl = {}
    for m in RE_ANGR_DECL.finditer(raw_code):
        size = _TYPE_SIZE.get(re.sub(r"\s+", " ", m.group(1).strip()), 0)
        decl[m.group(2)] = (int(m.group(4), 16), size, bool(m.group(3)))
    pieces = []                                  # (offset, bytes, line, var)
    for m in RE_STRCOPY.finditer(code):
        var = m.group(2)
        if var not in decl:
            continue
        data = unescape(m.group(3)).encode("latin-1")
        if m.group(1) in ("strcpy", "lstrcpyA", "wcscpy"):
            data += b"\x00"
        elif m.group(4):
            n = int(m.group(4), 0)
            data = (data + b"\x00" * n)[:n]
        pieces.append((decl[var][0], data, _line(code, m.start()), var))
    for m in RE_ASSIGN.finditer(code):
        var = m.group(1)
        if var in decl and not decl[var][2]:
            off, size, _ = decl[var]
            val = _value(m.group(2))
            size = size or max(1, (val.bit_length() + 7) // 8)
            pieces.append((off, (val & ((1 << (8 * size)) - 1)).to_bytes(size, "little"),
                           _line(code, m.start()), var))
    seen, uniq = set(), []
    for pc in pieces:
        if pc[0] not in seen:
            seen.add(pc[0])
            uniq.append(pc)
    uniq.sort(key=lambda pc: -pc[0])
    out, run, run_line, run_vars, prev_end = [], b"", 0, [], None

    def flush():
        if not run_vars:
            return []
        tag = "var=" + run_vars[0] + ("+" if len(run_vars) > 1 else "")
        return [Candidate(x, run_line, "stack", tag) for x in _printable_chunks(run)]

    for off, data, line, var in uniq:
        if prev_end is not None and off == prev_end:
            run += data
            run_vars.append(var)
            run_line = min(run_line, line)
        else:
            out += flush()
            run, run_line, run_vars = data, line, [var]
        prev_end = off - len(data)
    out += flush()
    return out


def rebuild(code: str, raw_code: str = None, mem=None) -> List[Candidate]:
    """code: comment-free code; raw_code: original (angr keeps offsets in comments);
    mem: MemoryMap of the data sections, to resolve stack slots loaded from .rodata."""
    raw_code = raw_code if raw_code is not None else code
    return _indexed(code) + _ghidra(code, mem) + _angr(raw_code, code)
