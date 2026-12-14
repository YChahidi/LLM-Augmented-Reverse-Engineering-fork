r"""
concat_paths.py — strings assembled at runtime from literal pieces.

    -O0 (angr)   strcat(v1, (a0 <= 5 ? "203.0." : "10.9."));
                 strcat(v1, (c == 120 ? "1.1" : "113.73"));
    -O2 (angr)   v4 = "203.0."; if (5 < a0) v4 = "10.9.";
                 v5 = stpcpy(v0, v4);  v6 = "113.73"; if (...) v6 = "1.1";
                 __strcpy_chk(v5, v6, ...);

Each copy into a buffer appends one *set of options*. The product of the sets gives
every value the buffer can hold. If one set has more than one option, the value
depends on the execution path: it is reported as POSSIBLE, never as confirmed.
Listing all of them means the real one is not missed (a missed IoC is invisible to
the analyst; a possible one is checked in seconds).
"""

import itertools
import re
from typing import Dict, List

from preprocessing import Candidate
from preprocessing.c_literals import unescape

LIT = r'L?"((?:[^"\\\n]|\\.)*)"'
RE_LIT_ASSIGN = re.compile(r"\b(\w+)\s*=\s*(?:\([^()]*\)\s*)?" + LIT + r"\s*;")
RE_TERNARY_ARG = re.compile(r"^\(?\s*[^?;]*\?\s*" + LIT + r"\s*:\s*" + LIT + r"\s*\)?$")
RE_COPY = re.compile(
    r"(?:\b(\w+)\s*=\s*)?\b(strcpy|stpcpy|strcat|strncpy|strncat|lstrcpyA|lstrcatA|wcscpy|wcscat|"
    r"__strcpy_chk|__stpcpy_chk|__strcat_chk|__stpcpy)\s*\(\s*&?(\w+)\s*,\s*")
COPY_RESETS = {"strcpy", "stpcpy", "strncpy", "lstrcpyA", "wcscpy", "__strcpy_chk", "__stpcpy_chk", "__stpcpy"}
MAX_COMBOS = 16


def _arg(code: str, start: int) -> str:
    """Source argument of a copy call: text up to the next top-level comma / closing paren."""
    depth, i, in_str = 0, start, False
    while i < len(code):
        c = code[i]
        if in_str:
            if c == "\\":
                i += 1
            elif c == '"':
                in_str = False
        elif c == '"':
            in_str = True
        elif c == "(":
            depth += 1
        elif c == ")":
            if depth == 0:
                break
            depth -= 1
        elif c == "," and depth == 0:
            break
        i += 1
    return code[start:i].strip()


def rebuild(code: str) -> List[Candidate]:
    """code: one function, comment-free."""
    var_opts: Dict[str, List[str]] = {}
    buffers: Dict[str, Dict] = {}
    alias: Dict[str, str] = {}
    events = sorted([(m.start(), "assign", m) for m in RE_LIT_ASSIGN.finditer(code)] +
                    [(m.start(), "copy", m) for m in RE_COPY.finditer(code)], key=lambda e: e[0])
    for pos, kind, m in events:
        if kind == "assign":
            var_opts.setdefault(m.group(1), [])
            v = unescape(m.group(2))
            if v not in var_opts[m.group(1)]:
                var_opts[m.group(1)].append(v)
            continue
        ret, fn, dest = m.group(1), m.group(2), m.group(3)
        src = _arg(code, m.end())
        lit = re.fullmatch(LIT, src)
        tern = RE_TERNARY_ARG.match(src)
        if lit:
            opts = [unescape(lit.group(1))]
        elif tern:
            opts = [unescape(tern.group(1)), unescape(tern.group(2))]
        elif re.fullmatch(r"\w+", src) and src in var_opts:
            opts = list(var_opts[src])
        else:
            opts = None
        buf = alias.get(dest, dest)
        if opts is None:                       # unknown piece: the chain cannot be rebuilt
            buffers.pop(buf, None)
            continue
        line = code.count("\n", 0, pos) + 1
        if fn in COPY_RESETS and dest not in alias:
            buffers[buf] = {"parts": [opts], "line": line}
        else:
            buffers.setdefault(buf, {"parts": [], "line": line})["parts"].append(opts)
        if ret:                                 # p = stpcpy(buf, ...): p points into buf
            alias[ret] = buf
    out = []
    for buf, b in buffers.items():
        parts = b["parts"]
        if len(parts) < 2:
            continue
        combos = 1
        for p in parts:
            combos *= len(p)
        if combos > MAX_COMBOS:
            continue
        branch = combos > 1
        for combo in itertools.product(*parts):
            out.append(Candidate("".join(combo), b["line"], "concat_branch" if branch else "concat",
                                 f"buffer {buf}" + (f", {combos} possible values" if branch else "")))
    return out
