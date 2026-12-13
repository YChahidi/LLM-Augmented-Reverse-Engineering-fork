"""
data_appendix.py — make the binary's data sections visible to a text pipeline.

A decompiler only prints what the code *references*: a XOR-encoded array in
.data appears as `&DAT_00104020` (Ghidra) or `g_404020` (angr), never as bytes.
The decompile step therefore appends a dump of the initialized data sections
to the pseudo-C, after a fixed marker. Each NUL-terminated item becomes either
a string literal (printable ASCII or UTF-16LE) or a byte array, so the normal
literal / byte-array / XOR logic applies to it unchanged.

This module is shared by tools/decompile_angr.py and tools/ghidra/ExportForLLM.py
(the Ghidra script re-implements `render` in Jython with the same output format).
"""

from typing import Iterable, List, Tuple

MARKER = "/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */"
MAX_ITEM = 1024


def _c_escape(s: str) -> str:
    out = []
    for ch in s:
        if ch in '\\"':
            out.append("\\" + ch)
        elif 32 <= ord(ch) < 127:
            out.append(ch)
        else:
            out.append("\\x%02x" % ord(ch))
    return "".join(out)


def _utf16_run(data: bytes, i: int) -> int:
    """Length in bytes of a printable UTF-16LE run starting at i (0 if none)."""
    j = i
    while j + 1 < len(data) and 32 <= data[j] < 127 and data[j + 1] == 0:
        j += 2
    return j - i if (j - i) // 2 >= 4 else 0


def items(data: bytes, base: int) -> List[Tuple[int, str, bytes]]:
    """Split a section into (address, kind, payload) with kind in {utf16, bytes}."""
    out, i, n = [], 0, len(data)
    while i < n:
        if data[i] == 0:
            i += 1
            continue
        k = _utf16_run(data, i)
        if k:
            out.append((base + i, "utf16", data[i:i + k]))
            i += k
            continue
        j = data.find(b"\x00", i)
        j = n if j == -1 else j
        if j - i >= 4:
            out.append((base + i, "bytes", data[i:min(j, i + MAX_ITEM)]))
        i = j
    return out


def render(sections: Iterable[Tuple[str, int, bytes]]) -> str:
    """sections: (name, start_address, raw_bytes)."""
    lines = ["", MARKER]
    for name, base, data in sections:
        lines.append(f"/* section {name} @ 0x{base:x} ({len(data)} bytes) */")
        for addr, kind, payload in items(data, base):
            if kind == "utf16":
                lines.append(f'static const wchar_t data_{addr:x}[] = L"{_c_escape(payload.decode("utf-16-le"))}";')
            elif all(32 <= b < 127 or b in (9, 10, 13) for b in payload):
                lines.append(f'static const char data_{addr:x}[] = "{_c_escape(payload.decode("latin-1"))}";')
            else:
                body = ", ".join(f"0x{b:02x}" for b in payload)
                lines.append(f"static const unsigned char data_{addr:x}[] = {{{body}, 0x00}};")
    return "\n".join(lines) + "\n"


def appendix_line(code: str) -> int:
    """1-based line of the marker, or 0 if the input has no appendix."""
    pos = code.find(MARKER)
    return code.count("\n", 0, pos) + 1 if pos >= 0 else 0
