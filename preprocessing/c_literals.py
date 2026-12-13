r"""
c_literals.py — find C string literals and decode their escape sequences.

Handles: \\ \" \n \t \xHH \ooo, wide/UTF prefixes (L"", u"", U"", u8""), and
adjacent-literal concatenation ("203.0." "113.7" -> "203.0.113.7"), which is
what the C compiler does and therefore what ends up in the binary.
"""

import re
from typing import List, Tuple

_SIMPLE = {"n": "\n", "t": "\t", "r": "\r", "0": "\0", "\\": "\\", '"': '"',
           "'": "'", "a": "\a", "b": "\b", "f": "\f", "v": "\v", "?": "?"}

# one literal: optional prefix, then "..." with escapes, on a single line
RE_LITERAL = re.compile(r'(?:\bL|\bu8|\bu|\bU)?"((?:[^"\\\n]|\\.)*)"')
# literals separated only by whitespace (possibly across lines) are concatenated
RE_CONCAT = re.compile(r'(?:(?:\bL|\bu8|\bu|\bU)?"(?:[^"\\\n]|\\.)*"\s*){2,}')
RE_CHAR = re.compile(r"'((?:[^'\\\n]|\\.){1,4})'")


def unescape(body: str) -> str:
    out, i, n = [], 0, len(body)
    while i < n:
        c = body[i]
        if c != "\\" or i + 1 >= n:
            out.append(c)
            i += 1
            continue
        e = body[i + 1]
        if e == "x":
            m = re.match(r"[0-9a-fA-F]{1,2}", body[i + 2:])
            if m:
                out.append(chr(int(m.group(0), 16)))
                i += 2 + len(m.group(0))
                continue
        if e in "01234567":
            m = re.match(r"[0-7]{1,3}", body[i + 1:])
            out.append(chr(int(m.group(0), 8)))
            i += 1 + len(m.group(0))
            continue
        out.append(_SIMPLE.get(e, e))          # unknown escape: compiler drops the backslash
        i += 2
    return "".join(out)


def char_value(body: str) -> int:
    """Value of a C character literal body such as 'a', '\\x41', '\\0'."""
    s = unescape(body)
    return ord(s[0]) if s else 0


def find_literals(code: str) -> List[Tuple[str, int]]:
    """Return (decoded_text, line) for every literal, plus the concatenations."""
    res = []
    for m in RE_LITERAL.finditer(code):
        res.append((unescape(m.group(1)), code.count("\n", 0, m.start()) + 1))
    for m in RE_CONCAT.finditer(code):
        parts = [unescape(p.group(1)) for p in RE_LITERAL.finditer(m.group(0))]
        res.append(("".join(parts), code.count("\n", 0, m.start()) + 1))
    return res
