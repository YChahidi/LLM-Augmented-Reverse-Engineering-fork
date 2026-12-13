"""
splitter.py — function-level segmentation of decompiled pseudo-C.

Used for (1) attributing every IoC to the function it comes from and
(2) sending the code to the LLM function by function when it is too long.
Works on comment-free code (see cleaner.strip_comments).
"""

import re
from dataclasses import dataclass
from typing import List

# "type name(args)" followed by "{" — the header may span several lines
RE_HEADER = re.compile(r"([A-Za-z_][\w\s\*]*?)\b([A-Za-z_]\w*)\s*\(([^;{}()]|\([^()]*\))*\)\s*\{", re.S)
_KEYWORDS = {"if", "for", "while", "switch", "return", "sizeof", "do", "else"}


@dataclass
class Function:
    name: str
    start_line: int
    end_line: int
    text: str


def split_functions(code: str) -> List[Function]:
    funcs, i, n = [], 0, len(code)
    while i < n:
        m = RE_HEADER.search(code, i)
        if not m:
            break
        name = m.group(2)
        open_brace = m.end() - 1
        # skip matches that are inside another construct
        if name in _KEYWORDS:
            i = m.end()
            continue
        depth, j = 0, open_brace
        in_str = None
        while j < n:
            c = code[j]
            if in_str:
                if c == "\\":
                    j += 1
                elif c == in_str:
                    in_str = None
            elif c in "\"'":
                in_str = c
            elif c == "{":
                depth += 1
            elif c == "}":
                depth -= 1
                if depth == 0:
                    break
            j += 1
        start = m.start(2)
        funcs.append(Function(
            name=name,
            start_line=code.count("\n", 0, start) + 1,
            end_line=code.count("\n", 0, j) + 1,
            text=code[m.start():j + 1],
        ))
        i = j + 1
    return funcs


def function_at(funcs: List[Function], line: int) -> str:
    for f in funcs:
        if f.start_line <= line <= f.end_line:
            return f.name
    return "<global>"
