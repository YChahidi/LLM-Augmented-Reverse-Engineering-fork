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
# gcc -O2 writes sin_family + sin_port + sin_addr in one 64-bit store:
#   *(unsigned long *)&v0.sin_family = 5436127098635878402;   (bytes: 02 00 | 11 5c | cb 00 71 4b)
RE_SOCKADDR64 = re.compile(r"\b(?:sin_family|sa_family)\s*=\s*(0x[0-9a-fA-F]{9,16}|\d{10,20})\b")
RE_INT_IP = re.compile(
    r"(?:\b(?:s_addr|sin_addr(?:\.s_addr)?|S_addr)\s*=\s*|\bhtonl\s*\(\s*)(?:\(\w+\)\s*)?(0x[0-9a-fA-F]{1,8}|\d{6,10})")


def _printable_ratio(s: str) -> float:
    return sum(32 <= ord(c) < 127 for c in s) / len(s) if s else 0.0


def decode_base64(text: str, line: int, accept: Callable[[str], bool] = None) -> List[Candidate]:
    """Printable result -> candidate. Binary result -> handed to the XOR brute force
    (layered obfuscation: XOR then Base64), if an `accept` test is given."""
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
    if accept and len(raw) >= 4:
        return [Candidate(c.text, line, "base64_xor", c.detail) for c in xor_candidates(raw, line, accept)]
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


_IOC_CHARS = set(b"0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ.-\\ _")


def xor_multi_candidates(data: bytes, line: int, accept: Callable[[str], bool],
                         max_keylen: int = 4, max_combos: int = 4096) -> List[Candidate]:
    """EXPERIMENTAL — NOT used by the extractor (red-team result, see eval/README):
    on the evasion corpus it produced 21 false positives (decoy strings decode to
    plausible "domains" under some 2-4 byte key) and still missed E02.

    Repeating-key XOR (key of 2..max_keylen bytes) without trying 256^n keys:
    each column i mod n is solved on its own, keeping only the key bytes that map
    every byte of that column to a character that can appear in an IoC. The few
    surviving combinations are then tested with `accept`."""
    from itertools import product
    out = []
    for piece in data.split(b"\x00"):
        if len(piece) < 8:
            continue
        for n in range(2, max_keylen + 1):
            cols = []
            for i in range(n):
                col = piece[i::n]
                cols.append([k for k in range(256) if all((b ^ k) in _IOC_CHARS for b in col)])
            total = 1
            for c in cols:
                total *= len(c)
            if total == 0 or total > max_combos:
                continue
            for key in product(*cols):
                if len(set(key)) == 1:          # single-byte key: already covered by xor_candidates
                    continue
                s = bytes(b ^ key[i % n] for i, b in enumerate(piece)).decode("latin-1")
                if accept(s):
                    out.append(Candidate(s, line, "xor_multi", "key=" + bytes(key).hex()))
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
    for m in RE_SOCKADDR64.finditer(code):
        b = (int(m.group(1), 0) & 0xFFFFFFFFFFFFFFFF).to_bytes(8, "little")
        if b[0] == 2 and b[1] == 0:          # AF_INET
            out.append(Candidate(".".join(str(x) for x in b[4:8]), code.count("\n", 0, m.start()) + 1,
                                 "int_ip", f"sockaddr_in 64-bit store, port {int.from_bytes(b[2:4], 'big')}"))
    for m in RE_INT_IP.finditer(code):
        v = int(m.group(1), 0) & 0xFFFFFFFF
        be = v.to_bytes(4, "big")
        # s_addr is stored in network order: on x86 the constant is the little-endian view
        order = be if "htonl" in m.group(0) else be[::-1]
        out.append(Candidate(".".join(str(b) for b in order), code.count("\n", 0, m.start()) + 1,
                             "int_ip", m.group(1)))
    return out
