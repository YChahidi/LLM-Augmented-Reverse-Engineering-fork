"""The LLM-first reverse-engineering path, with a scripted fake model (no Ollama needed)."""
import json
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

from llm import ollama_client, tools
from pipeline import analyze as pipeline

E02 = ROOT / "redteam" / "evasion" / "decompiled" / "angr-O0" / "E02_rolling_xor.c"
E03 = ROOT / "redteam" / "evasion" / "decompiled" / "angr-O0" / "E03_split_strings.c"


def fake_model(pass1, pass2=None, commentator=None):
    def gen(system, prompt, model=None):
        if "already analysed" in system:
            ans = pass2
        elif "Extractor facts" in prompt:
            ans = commentator
        else:
            ans = pass1
        if ans is None:
            return {"ok": False, "error": "scripted failure", "metrics": {}}
        return {"ok": True, "data": ans, "raw": json.dumps(ans), "metrics": {"wall_s": 0.1}}
    return gen


@pytest.fixture
def llm_on(monkeypatch):
    monkeypatch.setattr(ollama_client, "is_alive", lambda *a, **k: True)
    return monkeypatch


PASS1_E02 = {
    "summary": "Decodes two buffers with a 3-byte rolling XOR and prints them.",
    "attack_logic": "sub_401149 XORs a buffer with the key at 0x402004; main decodes the C2 IP and domain.",
    "functions": [{"name": "sub_401149", "role": "rolling XOR decoder", "lines": "1-200"},
                  {"name": "sub_DEADBEEF", "role": "encrypts the user's files", "lines": "1-2"}],
    "suspicious_apis": ["printf", "CryptEncrypt"],
    "iocs_seen": {"ips": ["185.220.101.4"], "domains": [], "registry_keys": []},
    "decoding_hypotheses": [
        {"function": "sub_401149", "method": "xor", "target": "&g_404010", "length": "0xc",
         "key_ref": "4202500", "key_length": 3},
        {"function": "sub_401149", "method": "xor", "target": "g_404020", "length": 16, "key": "k3y"},
        {"function": "main", "method": "xor", "target": "g_404010", "key": "0x99"}],
    "pseudo_code": "", "risk_level": "HIGH", "notes": ""}


@pytest.mark.skipif(not E02.exists(), reason="red-team set not built")
def test_llm_finds_what_the_engine_misses(llm_on):
    pass2 = {**{k: v for k, v in PASS1_E02.items() if k != "decoding_hypotheses"},
             "iocs": {"ips": ["203.0.113.72", "185.220.101.4"], "domains": ["rolling-xor.test"], "registry_keys": []}}
    llm_on.setattr(ollama_client, "generate_json", fake_model(PASS1_E02, pass2))
    r = pipeline.analyze(E02.read_text(), mode="reverse")
    assert r["iocs_engine"]["ips"] == []                                  # engine alone fails on E02
    final = {e["value"]: e["sources"] for t in r["iocs_final"] for e in r["iocs_final"][t]}
    assert final == {"203.0.113.72": ["llm+tool"], "rolling-xor.test": ["llm+tool"]}
    statuses = [t["status"] for t in r["reverse"]["tool_results"]]
    assert statuses == ["confirmed", "confirmed", "rejected"]            # the wrong key is caught
    assert [x["value"] for x in r["verification"]["rejections"]] == ["185.220.101.4"]
    bad = {(c["kind"], c["claim"]) for c in r["claims"]["claims"] if c["status"] == "unsupported"}
    assert ("function", "sub_DEADBEEF") in bad and ("api", "CryptEncrypt") in bad
    assert r["risk"]["final"] != "LOW"                                    # LLM findings count for risk


@pytest.mark.skipif(not E02.exists(), reason="red-team set not built")
def test_pass2_failure_falls_back_on_pass1_and_tools(llm_on):
    llm_on.setattr(ollama_client, "generate_json", fake_model(PASS1_E02, None))
    r = pipeline.analyze(E02.read_text(), mode="reverse")
    assert "pass 2" in r["llm"]["error"]
    assert set(r["iocs_simple"]["ips"]) == {"203.0.113.72"}


@pytest.mark.skipif(not E03.exists(), reason="red-team set not built")
def test_runtime_concatenation_is_accepted_only_from_real_pieces():
    code = E03.read_text()
    ok, bad = tools.run_tools([{"method": "concat", "target": '"203.0." + "113.73"'},
                               {"method": "concat", "target": '"203.0." + "113.99"'}], code)
    assert ok["status"] == "confirmed" and ok["iocs"] == {"ips": ["203.0.113.73"]}
    assert bad["status"] == "rejected"


def test_commentator_mode_still_works(llm_on):
    code = 'void main(void){ char *ip = "203.0.113.42"; }'
    comm = {"summary": "prints an IP", "attack_logic": "", "functions": [], "suspicious_apis": [],
            "iocs_mentioned": {"ips": ["203.0.113.42", "203.0.113.4"]}, "risk_level": "LOW", "notes": ""}
    llm_on.setattr(ollama_client, "generate_json", fake_model(None, None, comm))
    r = pipeline.analyze(code, mode="commentator")
    assert r["llm"]["used"] and r["reverse"] is None
    assert [x["value"] for x in r["verification"]["rejections"]] == ["203.0.113.4"]


def test_llm_never_sees_engine_results_in_reverse_mode(llm_on):
    seen = []

    def gen(system, prompt, model=None):
        seen.append(prompt)
        return {"ok": False, "error": "x", "metrics": {}}
    llm_on.setattr(ollama_client, "generate_json", gen)
    pipeline.analyze('void main(void){ char *ip = "203.0.113.42"; }', mode="reverse")
    assert seen and "Extractor facts" not in seen[0]
