"""
patterns.py — IoC recognisers with validation and noise filtering.

Each finder returns (normalized_value, reason_if_discarded_or_None), so that the
extractor can report WHY a candidate was dropped (false-positive analysis).
"""

import ipaddress
import re
from typing import List, Optional, Tuple

# ── IPv4 ─────────────────────────────────────────────────────────────────────
# not preceded by a digit/dot (OIDs, versions) and not followed by ".digit"
RE_IP = re.compile(r"(?<![\d.])((?:\d{1,3}\.){3}\d{1,3})(?!\d|\.\d)")
RE_VERSION_CTX = re.compile(r"(?:\bv|version\s*|ver\.?\s*)$", re.I)
_MASK_OCTETS = {0, 128, 192, 224, 240, 248, 252, 254, 255}


def find_ips(text: str) -> List[Tuple[str, Optional[str]]]:
    out = []
    for m in RE_IP.finditer(text):
        ip = m.group(1)
        octets = [int(o) for o in ip.split(".")]
        if any(o > 255 for o in octets):
            continue
        if RE_VERSION_CTX.search(text[max(0, m.start() - 10):m.start()]):
            out.append((ip, "version number"))
            continue
        addr = ipaddress.IPv4Address(ip)
        if ip in ("0.0.0.0", "255.255.255.255"):
            out.append((ip, "unspecified/broadcast address"))
        elif octets[0] == 255 and all(o in _MASK_OCTETS for o in octets):
            out.append((ip, "netmask"))
        elif addr.is_loopback:
            out.append((ip, "loopback"))
        else:
            out.append((ip, None))
    return out


# ── Domains ──────────────────────────────────────────────────────────────────
TLDS = set("""
com net org info biz io co me tv cc ws mobi pro xyz top site online club shop store live tech
space website fun icu vip buzz link click download loan win cam monster sbs cfd lol
app dev ai cloud
gov edu mil int arpa onion test example local localhost invalid lan corp internal
ru su ua by kz cn hk tw jp kr in pk ir iq sy tr il sa ae qa eg ma dz tn ly ng za ke gh
de fr uk it es pt nl be ch at se no dk fi pl cz sk hu ro bg gr hr si rs ba al md lt lv ee ie is
us ca mx br ar cl pe ve uy bo ec au nz id my sg th vn ph la kh mm bd lk np to tk ml ga cf gq pw
nu st fm am cx gs tc vg sh ac re eu asia
""".split())
# Deliberately NOT in the list although they are real TLDs: host, name, date, work, zone, bar,
# network, email, support, ... They collide with identifiers and option names found in benign
# binaries (curl: "url.host"). Trade-off measured in eval/results (section B).
# TLDs that are also common file extensions: two-label names using them are filenames
FILE_EXT_TLDS = {"py", "sh", "pl", "rs", "md", "so", "ps", "cc", "zip", "mov", "pm", "ini", "dll", "exe", "sys"}
RE_DOMAIN = re.compile(
    r"(?<![A-Za-z0-9\-.])((?:[A-Za-z0-9](?:[A-Za-z0-9\-]{0,61}[A-Za-z0-9])?\.)+([A-Za-z]{2,24}))(?![A-Za-z0-9\-])")


def find_domains(text: str) -> List[Tuple[str, Optional[str]]]:
    out = []
    for m in RE_DOMAIN.finditer(text):
        dom, tld = m.group(1).lower(), m.group(2).lower()
        if tld not in TLDS:
            continue
        labels = dom.split(".")
        if len(labels) == 2 and tld in FILE_EXT_TLDS:
            out.append((dom, "probable filename"))
        else:
            out.append((dom, None))
    return out


# ── Registry keys ────────────────────────────────────────────────────────────
_ROOTS = {"HKEY_LOCAL_MACHINE": "HKLM", "HKEY_CURRENT_USER": "HKCU", "HKEY_CLASSES_ROOT": "HKCR",
          "HKEY_USERS": "HKU", "HKEY_CURRENT_CONFIG": "HKCC",
          "HKLM": "HKLM", "HKCU": "HKCU", "HKCR": "HKCR", "HKU": "HKU", "HKCC": "HKCC"}
RE_REG = re.compile(r"\b(HKEY_LOCAL_MACHINE|HKEY_CURRENT_USER|HKEY_CLASSES_ROOT|HKEY_USERS|"
                    r"HKEY_CURRENT_CONFIG|HKLM|HKCU|HKCR|HKU|HKCC)\\([^\"\x00-\x1f\\]+(?:\\[^\"\x00-\x1f\\]+)*)",
                    re.I)
# predefined-key handles as they appear in decompiled code
HKEY_CONSTANTS = {0x80000000: "HKCR", 0x80000001: "HKCU", 0x80000002: "HKLM",
                  0x80000003: "HKU", 0x80000005: "HKCC"}


def normalize_reg(root: str, path: str) -> str:
    return f"{_ROOTS[root.upper()]}\\{path.strip().rstrip('.,;')}"


def find_registry(text: str) -> List[Tuple[str, Optional[str]]]:
    return [(normalize_reg(m.group(1), m.group(2)), None) for m in RE_REG.finditer(text)]


FINDERS = {"ips": find_ips, "domains": find_domains, "registry_keys": find_registry}


def is_valid(ioc_type: str, value: str) -> bool:
    """True if `value` is, as a whole, a well-formed IoC of that type (used by the verifier)."""
    v = value.strip()
    if ioc_type == "ips":
        return any(ip == v and r is None for ip, r in find_ips(v))
    if ioc_type == "domains":
        return any(d == v.lower() and r is None for d, r in find_domains(v))
    if ioc_type == "registry_keys":
        m = RE_REG.fullmatch(v)
        return bool(m)
    return False


def has_ioc(text: str) -> bool:
    return any(r is None for f in FINDERS.values() for _, r in f(text))


def ioc_coverage(text: str) -> float:
    """Share of `text` taken by its longest valid IoC (0 if none)."""
    best = max((len(v) for f in FINDERS.values() for v, r in f(text) if r is None), default=0)
    return best / len(text) if text else 0.0


_NATURAL = re.compile(r"^[A-Za-z0-9 \t\n\-_.,:;/%()=+!?'\"@*<>\[\]]*$")


def is_natural_text(text: str) -> bool:
    """Readable text (option names, messages, format strings). Such a literal is not
    tried as a XOR buffer: key 0x03 maps '-' to '.', so "happy-eyeballs-timeout-ms"
    would otherwise decode to the 'domain' kbssz.fzfaboop.wjnflvw.np."""
    if not _NATURAL.match(text):
        return False
    letters = [c for c in text.lower() if c.isalpha()]
    if len(letters) < len(text) / 3:
        return False
    if any(sep in text for sep in " -_%/:,="):         # words, options, format strings
        return True
    vowels = sum(c in "aeiouy" for c in letters) / len(letters)
    return 0.25 <= vowels <= 0.7                          # "kernel32" yes, "prqlrlssqlss" no


def looks_like_encoded_ioc(text: str) -> bool:
    """Acceptance test for a brute-forced XOR key: an encoded buffer normally holds
    one IoC and little else. Without this, key 0x0e turns spaces into dots and any
    sentence becomes a list of 'domains'."""
    t = text.strip()
    best = max((len(v) for f in FINDERS.values() for v, r in f(t) if r is None), default=0)
    return best >= 7 and best / len(t) >= 0.6
