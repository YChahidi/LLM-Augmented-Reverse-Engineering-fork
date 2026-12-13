"""Every adversarial LLM answer of eval/evaluate.py must be decided correctly by verifier v2."""
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from eval.evaluate import ATTACK_CODE, ATTACKS
from extractor.extractor import extract_from_code
from verification.verifier import verify_llm_iocs

DET = extract_from_code(ATTACK_CODE)


@pytest.mark.parametrize("name,claim,expected", ATTACKS, ids=[a[0] for a in ATTACKS])
def test_attack(name, claim, expected):
    r = verify_llm_iocs(claim, ATTACK_CODE, DET)
    accepted = sum(len(v) for v in r["verified"].values())
    claimed = sum(len(v) for v in claim.values())
    assert (accepted == claimed) if expected == "accept" else (accepted == 0)


def test_registry_native_form_and_case_are_accepted():
    code = ('void f(void){ RegOpenKeyExA(0xffffffff80000001, "Software\\\\Microsoft\\\\Windows\\\\'
            'CurrentVersion\\\\Run", 0, 2, &h);\n RegSetValueExA(h, "Upd", 0, 1, x, 1); }')
    det = extract_from_code(code)
    assert det["registry_keys"] == ["HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Run\\Upd"]
    r = verify_llm_iocs({"registry_keys": ["hkcu\\SOFTWARE\\microsoft\\windows\\currentversion\\run\\upd"]},
                        code, det)
    assert r["total_verified"] == 1
    native = verify_llm_iocs({"registry_keys": ["\\Registry\\User\\Software\\Run"]}, code, det)
    assert native["total_verified"] == 0          # normalised (HKU...) but not in the code: still rejected
