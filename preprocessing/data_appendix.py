"""
data_appendix.py — make the binary's data sections visible to a text pipeline.

A decompiler only prints what the code *references*: a XOR-encoded array in
.data appears as `&DAT_00104020` (Ghidra) or `g_404020` (angr), never as bytes.
The decompile step therefore appends a dump of the initialized data sections
to the pseudo-C, after a fixed marker:

* each NUL-terminated run of >= 4 bytes becomes a string literal (printable
  ASCII or UTF-16LE) or a byte array, so the literal / byte-array / XOR logic
  of the extractor applies to it unchanged;
* runs of 1-3 bytes are listed in a `/* bytes ADDR:HEX ... */` comment (a
  3-byte XOR key such as "k3y", or a buffer whose XOR key turned dots into NULs).

Because every non-zero byte is listed and the section size is given, the dump
is a complete memory map: `MemoryMap` re-reads any address range from it
(that is what the LLM's decoding tools use).

Shared by pipeline/decompile_angr.py and pipeline/ghidra/ExportForLLM.py
(the Ghidra script re-implements `render` in Jython with the same output).
"""

import re
from typing import Dict, Iterable, List, Optional, Tuple

MARKER = "/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */"
MAX_ITEM = 4096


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
    """Split a section into (address, kind, payload), kind in {utf16, bytes, short}."""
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
        while j - i > MAX_ITEM:                       # very long runs are cut in chunks
            out.append((base + i, "bytes", data[i:i + MAX_ITEM]))
            i += MAX_ITEM
        out.append((base + i, "bytes" if j - i >= 4 else "short", data[i:j]))
        i = j
    return out


def render(sections: Iterable[Tuple[str, int, bytes]]) -> str:
    """sections: (name, start_address, raw_bytes)."""
    lines = ["", MARKER]
    for name, base, data in sections:
        lines.append(f"/* section {name} @ 0x{base:x} ({len(data)} bytes) */")
        short = []
        for addr, kind, payload in items(data, base):
            if kind == "short":
                short.append(f"{addr:x}:{payload.hex()}")
            elif kind == "utf16":
                lines.append(f'static const wchar_t data_{addr:x}[] = L"{_c_escape(payload.decode("utf-16-le"))}";')
            elif all(32 <= b < 127 or b in (9, 10, 13) for b in payload):
                lines.append(f'static const char data_{addr:x}[] = "{_c_escape(payload.decode("latin-1"))}";')
            else:
                body = ", ".join(f"0x{b:02x}" for b in payload)
                lines.append(f"static const unsigned char data_{addr:x}[] = {{{body}, 0x00}};")
        for k in range(0, len(short), 12):
            lines.append("/* bytes " + " ".join(short[k:k + 12]) + " */")
    return "\n".join(lines) + "\n"


def appendix_line(code: str) -> int:
    """1-based line of the marker, or 0 if the input has no appendix."""
    pos = code.find(MARKER)
    return code.count("\n", 0, pos) + 1 if pos >= 0 else 0


# ─────────────────────────────────────────────────────────────────────────────
# Memory map: read back any address from the appendix
# ─────────────────────────────────────────────────────────────────────────────
RE_SECTION = re.compile(r"/\* section (\S+) @ 0x([0-9a-fA-F]+) \((\d+) bytes\) \*/")
RE_STR = re.compile(r'static const (char|wchar_t) data_([0-9a-f]+)\[\] = L?"((?:[^"\\]|\\.)*)";')
RE_ARR = re.compile(r"static const unsigned char data_([0-9a-f]+)\[\] = \{([^}]*)\};")
RE_SHORT = re.compile(r"\b([0-9a-f]+):([0-9a-f]+)\b")


class MemoryMap:
    """Initialized data sections rebuilt from the appendix (gaps are zero bytes)."""

    def __init__(self, code: str):
        self.sections: Dict[str, Tuple[int, bytearray]] = {}
        if MARKER not in code:
            return
        from preprocessing.c_literals import unescape
        current = None
        for line in code.split(MARKER, 1)[1].split("\n"):
            m = RE_SECTION.search(line)
            if m:
                current = (m.group(1), int(m.group(2), 16))
                self.sections[current[0]] = (current[1], bytearray(int(m.group(3))))
                continue
            if current is None:
                continue
            m = RE_STR.search(line)
            if m:
                text = unescape(m.group(3))
                raw = text.encode("utf-16-le") if m.group(1) == "wchar_t" else text.encode("latin-1")
                self._put(int(m.group(2), 16), raw)
                continue
            m = RE_ARR.search(line)
            if m:
                vals = [int(v, 16) for v in re.findall(r"0x([0-9a-fA-F]{2})", m.group(2))]
                if vals and vals[-1] == 0:
                    vals = vals[:-1]
                self._put(int(m.group(1), 16), bytes(vals))
                continue
            if line.startswith("/* bytes "):
                for a, h in RE_SHORT.findall(line):
                    self._put(int(a, 16), bytes.fromhex(h))

    def _put(self, addr: int, data: bytes):
        for base, buf in self.sections.values():
            if base <= addr < base + len(buf):
                off = addr - base
                buf[off:off + len(data)] = data[:len(buf) - off]
                return

    def contains(self, addr: int) -> bool:
        return any(base <= addr < base + len(buf) for base, buf in self.sections.values())

    def read(self, addr: int, length: Optional[int] = None, max_len: int = 1024) -> Optional[bytes]:
        """`length` bytes at `addr`, or up to the first NUL if length is None."""
        for base, buf in self.sections.values():
            if base <= addr < base + len(buf):
                off = addr - base
                if length is not None:
                    return bytes(buf[off:off + length])
                end = buf.find(b"\x00", off)
                end = len(buf) if end == -1 else end
                return bytes(buf[off:min(end, off + max_len)])
        return None
