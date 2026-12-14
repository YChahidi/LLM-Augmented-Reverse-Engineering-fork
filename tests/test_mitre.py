import sys
from pathlib import Path

PROJECT_ROOT = Path(__file__).resolve().parent.parent
if str(PROJECT_ROOT) not in sys.path:
    sys.path.insert(0, str(PROJECT_ROOT))

from mitre.mapper import map_mitre


def test_mitre_mapping():
    code = 'RegSetValue(hKey, "Run", ...); connect(sock, ...);'
    mappings = map_mitre(code)
    tech_ids = {m["id"] for m in mappings}

    # Should detect persistence and network API
    assert "T1112" in tech_ids or "T1547.001" in tech_ids
    assert "T1095" in tech_ids


GHIDRA_REVIEW = PROJECT_ROOT / "tests" / "fixtures" / "ghidra_review"
EXPECTED = {"S06": {"ips": ["192.0.2.10"]}, "S07": {"domains": ["example.org"]},
            "S09": {"domains": ["example.org"]}, "S10": {"ips": ["198.51.100.8", "203.0.113.7"]}}


def test_ghidra_review_cases():
    """Real Ghidra 12.2 exports (team review): literals found, invalid address rejected,
    and no T1071 for a string that is only returned (BUG-001 regression)."""
    from pipeline.analyze import analyze
    for i in range(1, 11):
        sid = f"S{i:02d}"
        r = analyze((GHIDRA_REVIEW / f"{sid}.c").read_text(), use_llm=False)
        want = {"ips": [], "domains": [], "registry_keys": [], **EXPECTED.get(sid, {})}
        assert r["iocs_simple"] == want, sid
        assert [m["id"] for m in r["mitre"]] == [], sid
        assert r["risk"]["final"] == "LOW", sid
