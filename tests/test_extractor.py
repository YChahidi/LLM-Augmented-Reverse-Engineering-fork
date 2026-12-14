import sys
from pathlib import Path

# Add project root to path
PROJECT_ROOT = Path(__file__).resolve().parent.parent
if str(PROJECT_ROOT) not in sys.path:
    sys.path.insert(0, str(PROJECT_ROOT))

from extractor.extractor import extract_from_code, extract


def test_plain_extraction():
    code = 'char *ip = "192.168.1.100"; char *host = "evil.com";'
    res = extract_from_code(code)
    assert "192.168.1.100" in res["ips"]
    assert "evil.com" in res["domains"]


def test_synthetic_sample_extraction():
    sample_file = PROJECT_ROOT / "synthetic_dataset" / "samples" / "sample_01_plain.c"
    if sample_file.exists():
        res = extract(str(sample_file))
        assert len(res["ips"]) > 0
        assert len(res["domains"]) > 0


def test_ghidra_O2_synthetic_exports():
    """Ghidra 12.2 -O2 exports (team evaluation, 14 Dec 2026): 17/24 with 3 false positives
    before the fixes (registry handle passed as an array, stack slots loaded from .rodata
    with DAT_/_UNK_ or a string-label slice, .rodata fragment of the rebuilt key)."""
    import json
    from pathlib import Path
    from extractor.extractor import extract_detailed
    root = Path(__file__).resolve().parent.parent
    files = sorted((root / "data" / "decompiled" / "ghidra-O2").glob("*.c"))
    assert len(files) == 8
    for f in files:
        gt = json.loads((root / "synthetic_dataset" / "ground_truth" / f"{f.stem}.json").read_text())["iocs"]
        got = extract_detailed(f.read_text())["iocs"]
        for t in ("ips", "domains", "registry_keys"):
            assert {i["value"] for i in got[t]} == set(gt[t]), (f.stem, t)
