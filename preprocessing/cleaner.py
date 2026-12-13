"""
cleaner.py — line-preserving cleanup of decompiled pseudo-C.

Comments are removed because they are not part of the binary: in the synthetic
sources they even contain the decoded IoCs ("/* decodes to: ... */"), which
would make any evaluation on sources meaningless. Newlines are kept so that
line numbers stay valid after cleaning.
"""

import re

_DECOMPILER_TYPES = {
    # Ghidra
    "undefined1": "uint8_t", "undefined2": "uint16_t", "undefined4": "uint32_t",
    "undefined8": "uint64_t", "undefined": "uint8_t",
}


def strip_comments(code: str) -> str:
    """Remove // and /* */ comments, keep string literals and line structure."""
    out = []
    i, n = 0, len(code)
    while i < n:
        c = code[i]
        nxt = code[i + 1] if i + 1 < n else ""
        if c in "\"'":                        # literal: copy verbatim
            q = c
            j = i + 1
            while j < n and code[j] != q:
                if code[j] == "\\":
                    j += 1
                if j < n and code[j] == "\n":   # unterminated literal: stop at EOL
                    break
                j += 1
            out.append(code[i:j + 1])
            i = j + 1
        elif c == "/" and nxt == "/":
            j = code.find("\n", i)
            j = n if j == -1 else j
            i = j                              # newline itself is kept
        elif c == "/" and nxt == "*":
            j = code.find("*/", i + 2)
            j = n if j == -1 else j + 2
            out.append("\n" * code.count("\n", i, j))
            i = j
        else:
            out.append(c)
            i += 1
    return "".join(out)


def normalize_types(code: str) -> str:
    """Replace Ghidra 'undefinedN' types by standard ones (helps the LLM, not the extractor)."""
    return re.sub(r"\b(undefined[1248]?)\b", lambda m: _DECOMPILER_TYPES[m.group(1)], code)


def clean(code: str) -> str:
    return normalize_types(strip_comments(code))
