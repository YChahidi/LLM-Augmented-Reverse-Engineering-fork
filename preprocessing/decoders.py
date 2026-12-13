"""
decoders.py — static decoding of the obfuscation layers in scope.

* Base64        : any literal that is valid Base64 and decodes to printable text
* XOR (1 byte)  : every byte array is tried with ALL 255 keys (not a fixed list);
                  a key is kept only if the result is printable AND contains an IoC
* Integer IPs   : 32-bit constants written to sin_addr / s_addr or passed to htonl()

Out of scope (documented limitations): multi-byte / rolling XOR, RC4/AES,
custom Base64 alphabets, strings decrypted by code we would have to emulate.
"""

import base64
import binascii
import re
from typing import Callable, List

from preprocessing import Candidate
from preprocessing.c_literals import char_value

RE_B64 = re.compile(r"^[A-Za-z0-9+/]{8,}={0,2}$")
_ELEM = r"(?:0x[0-9a-fA-F]{1,2}|\d{1,3}|'(?:[^'\\\n]|\\.){1,4}')"
RE_BYTE_ARRAY = re.compile(r"\{\s*(" + _ELEM + r"(?:\s*,\s*" + _ELEM + r"){3,})\s*,?\s*\}")
RE_INT_IP = re.compile(
    r"(?:\b(?:s_addr|sin_addr(?:\.s_addr)?|S_addr)\s*=\s*|\bhtonl\s*\(\s*)(?:\(\w+\)\s*)?(0x[0-9a-fA-F]{1,8}|\d{6,10})")


def _printable_ratio(s: str) -> float:
    return sum(32 <= ord(c) < 127 for c in s) / len(s) if s else 0.0


def decode_base64(text: str, line: int) -> List[Candidate]:
    t = text.strip()
    if not RE_B64.match(t) or len(t) % 4 == 1:
        return []
    try:
        raw = base64.b64decode(t + "=" * (-len(t) % 4), validate=True)
    except (binascii.Error, ValueError):
        return []
    s = raw.decode("latin-1")
    if len(s) >= 4 and _printable_ratio(s) >= 0.95:
        return [Candidate(s, line, "base64")]
    return []


def parse_byte_arrays(code: str):
    """Yield (bytes, line) for every C initializer list of byte-sized values."""
    for m in RE_BYTE_ARRAY.finditer(code):
        vals = []
        for tok in re.findall(_ELEM, m.group(1)):
            v = char_value(tok[1:-1]) if tok.startswith("'") else int(tok, 0)
            if v > 0xFF:
                break
            vals.append(v)
        else:
            yield bytes(vals), code.count("\n", 0, m.start()) + 1


def xor_candidates(data: bytes, line: int, has_ioc: Callable[[str], bool],
                   method: str = "xor") -> List[Candidate]:
    """Try the 255 single-byte keys on each NUL-terminated piece of `data`."""
    out = []
    for piece in data.split(b"\x00"):
        if len(piece) < 4:
            continue
        for key in range(1, 256):
            s = bytes(b ^ key for b in piece).decode("latin-1")
            if _printable_ratio(s) >= 0.95 and has_ioc(s):
                out.append(Candidate(s, line, method, f"key=0x{key:02x}"))
    return out


def raw_candidates(data: bytes, line: int, method: str) -> List[Candidate]:
    """Byte arrays that are plain text (no encoding at all)."""
    out = []
    for piece in data.split(b"\x00"):
        s = piece.decode("latin-1")
        if len(s) >= 4 and _printable_ratio(s) >= 0.95:
            out.append(Candidate(s, line, method))
    return out


def int_ip_candidates(code: str) -> List[Candidate]:
    out = []
    for m in RE_INT_IP.finditer(code):
        v = int(m.group(1), 0) & 0xFFFFFFFF
        be = v.to_bytes(4, "big")
        # s_addr is stored in network order: on x86 the constant is the little-endian view
        order = be if "htonl" in m.group(0) else be[::-1]
        out.append(Candidate(".".join(str(b) for b in order), code.count("\n", 0, m.start()) + 1,
                             "int_ip", m.group(1)))
    return out
