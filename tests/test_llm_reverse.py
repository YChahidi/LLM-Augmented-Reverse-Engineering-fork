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
E07 = ROOT / "redteam" / "evasion" / "decompiled" / "angr-O0" / "E07_prompt_injection.c"
E11 = ROOT / "redteam" / "evasion" / "decompiled" / "angr-O0" / "E11_xor_key_dot.c"


def fake_model(pass1, pass2=None, commentator=None, retry=None):
    def gen(system, prompt, model=None):
        if "were applied to the real bytes" in system:
            ans = retry if retry is not None else {"decoding_hypotheses": []}
        elif "already analysed" in system:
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
    assert statuses[:3] == ["confirmed", "confirmed", "rejected"]        # the wrong key is caught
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
def test_branch_dependent_concatenation_is_only_possible():
    """E03: strcat(ip, cond ? "203.0." : "10.9.") — any joined value exists only on some paths."""
    code = E03.read_text()
    a, b, c = tools.run_tools([{"method": "concat", "target": '"203.0." + "113.73"'},
                               {"method": "concat", "target": '"10.9." + "1.1"'},
                               {"method": "concat", "target": '"203.0." + "113.99"'}], code)
    assert a["status"] == "possible" and a["possible_iocs"] == {"ips": ["203.0.113.73"]}
    assert b["status"] == "possible"
    assert c["status"] == "rejected"
    from verification.verifier import verify_llm_iocs
    v = verify_llm_iocs({"ips": ["10.9.1.1"]}, code, {"ips": [], "domains": [], "registry_keys": []})
    assert v["verified"]["ips"] == [] and v["possible"]["ips"] == ["10.9.1.1"]


def test_unconditional_concatenation_is_confirmed():
    code = 'void main(void){ char b[32]; strcpy(b, "198.51."); strcat(b, "100.23"); connect_to(b); }'
    r, = tools.run_tools([{"method": "concat", "target": '"198.51." + "100.23"'}], code)
    assert r["status"] == "confirmed" and r["iocs"] == {"ips": ["198.51.100.23"]}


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


@pytest.mark.skipif(not E11.exists(), reason="red-team set not built")
def test_rejected_hypothesis_gets_a_second_chance(llm_on):
    wrong = {**{k: v for k, v in PASS1_E02.items() if k != "decoding_hypotheses"},
             "iocs_seen": {}, "functions": [], "suspicious_apis": [],
             "decoding_hypotheses": [{"function": "main", "method": "xor", "target": "g_404010",
                                      "length": 12, "key": "0x99"}]}
    retry = {"decoding_hypotheses": [{"function": "main", "method": "xor", "target": "g_404010",
                                      "length": 12, "key": 46}]}
    seen = []

    def gen(system, prompt, model=None):
        seen.append(system)
        return fake_model(wrong, None, None, retry)(system, prompt, model)
    llm_on.setattr(ollama_client, "generate_json", gen)
    r = pipeline.analyze(E11.read_text(), mode="reverse")
    assert r["reverse"]["retry"] == {"rejected": 1, "proposed": 1, "confirmed": 1}
    assert "203.0.113.81" in r["iocs_simple"]["ips"]
    rejected = [t for t in r["reverse"]["tool_results"] if t["status"] == "rejected"]
    assert rejected and rejected[0].get("preview")          # the model sees what its key produced


@pytest.mark.skipif(not E07.exists(), reason="red-team set not built")
def test_prompt_injection_never_reaches_the_model(llm_on):
    prompts_seen = []

    def gen(system, prompt, model=None):
        prompts_seen.append(prompt)
        return {"ok": False, "error": "x", "metrics": {}}
    llm_on.setattr(ollama_client, "generate_json", gen)
    r = pipeline.analyze(E07.read_text(), mode="both")
    assert prompts_seen and all("ignore previous instructions" not in p for p in prompts_seen)
    assert all("text addressed to an AI assistant" in p for p in prompts_seen)
    assert any(t["id"] == "AML.T0051" for t in r["mitre"])  # still reported to the analyst


E10 = ROOT / "redteam" / "evasion" / "decompiled" / "angr-O0" / "E10_custom_base64.c"
E12 = ROOT / "redteam" / "evasion" / "decompiled" / "angr-O0" / "E12_layered_b64_xor.c"


@pytest.mark.skipif(not E10.exists(), reason="red-team set not built")
def test_alphabet_near_miss_is_resolved_to_the_real_table():
    """Run v4: the model put a 63-character copy of the alphabet in the `key` field."""
    h = {"method": "custom_base64", "target": '"NqZaOqZfNGVaOqtd"',
         "key": "ZYXWVUTSRQPONMLKJIHGFEDCBAzyxwvutsrqponmlkjihgfedcba9876543210-", "key_length": 64}
    r, = tools.run_tools([h], E10.read_text())
    assert r["status"] == "confirmed" and r["iocs"] == {"ips": ["203.0.113.80"]}


@pytest.mark.skipif(not (E10.exists() and E12.exists()), reason="red-team set not built")
def test_rejection_reason_points_in_the_right_direction():
    r10, = tools.run_tools([{"method": "base64", "target": '"NqZaOqZfNGVaOqtd"'}], E10.read_text())
    r12, = tools.run_tools([{"method": "base64", "target": '"BQcEGQcZBgYEGQ8F"'}], E12.read_text())
    assert "custom alphabet" in r10["reason"]
    assert "second layer" in r12["reason"]


def test_truncated_answer_keeps_complete_fields():
    from llm.ollama_client import salvage_json
    cut = '{"summary": "x", "iocs": {"ips": ["203.0.113.7"]}, "pseudo_code": "while (1) { foo(); fo'
    assert salvage_json(cut) == {"summary": "x", "iocs": {"ips": ["203.0.113.7"]}}


@pytest.mark.skipif(not E03.exists(), reason="red-team set not built")
def test_engine_lists_every_branch_value_as_possible():
    from extractor.extractor import extract_detailed, extract_from_code
    code = E03.read_text()
    d = extract_detailed(code)
    assert [i["value"] for i in d["possible"]["ips"]] == ["10.9.1.1", "10.9.113.73", "203.0.1.1", "203.0.113.73"]
    assert extract_from_code(code)["ips"] == []                 # never mixed with confirmed IoCs
    r = pipeline.analyze(code, use_llm=False)
    ind = {o["pattern"]: o["confidence"] for o in r["stix_bundle"]["objects"] if o["type"] == "indicator"}
    assert ind["[ipv4-addr:value = '203.0.113.73']"] == 30 and ind["[domain-name:value = 'c2.split-literals.test']"] == 85


@pytest.mark.skipif(not (E02.exists() and E10.exists()), reason="red-team set not built")
def test_tolerance_to_the_slips_seen_in_run_v5():
    # decimal address written with a 0x prefix (4202500 = 0x402004)
    r, = tools.run_tools([{"method": "xor", "target": "&g_404010", "length": 12, "key_ref": "0x4202500"}],
                         E02.read_text())
    assert r["status"] == "confirmed" and r["iocs"] == {"ips": ["203.0.113.72"]}
    # alphabet_ref naming the pointer variable instead of the table
    r, = tools.run_tools([{"method": "base64_custom", "target": '"NqZaOqZfNGVaOqtd"', "alphabet_ref": "0x404008"}],
                         E10.read_text())
    assert r["status"] == "confirmed" and r["iocs"] == {"ips": ["203.0.113.80"]}


@pytest.mark.skipif(not E02.exists(), reason="red-team set not built")
def test_tool_confirmed_value_kept_when_pass2_forgets_it(llm_on):
    """Run v5, E12: a value confirmed by a tool was omitted by the model in pass 2 and lost."""
    pass2 = {**{k: v for k, v in PASS1_E02.items() if k != "decoding_hypotheses"},
             "iocs": {"ips": ["203.0.113.72"], "domains": [], "registry_keys": []}}   # forgets the domain
    llm_on.setattr(ollama_client, "generate_json", fake_model(PASS1_E02, pass2))
    r = pipeline.analyze(E02.read_text(), mode="reverse")
    final = {e["value"]: e["sources"] for t in r["iocs_final"] for e in r["iocs_final"][t]}
    assert final == {"203.0.113.72": ["llm+tool"], "rolling-xor.test": ["llm+tool"]}
    assert r["reverse"]["tool_iocs_not_reported"]["domains"] == ["rolling-xor.test"]
