"""Regression on the decompiled datasets (skipped if `pipeline/build_dataset.py` was not run)."""
import json
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))

from extractor.extractor import extract_from_code

TYPES = ("ips", "domains", "registry_keys")


def _score(files, gt_dir, in_scope_only=False):
    tp = fp = fn = 0
    for f in files:
        gt = json.loads((gt_dir / f"{f.stem}.json").read_text())
        if in_scope_only and not gt.get("in_scope", True):
            continue
        oos = set(gt.get("out_of_scope_iocs", []))
        pred = extract_from_code(f.read_text(errors="ignore"))
        for t in TYPES:
            g, p = set(gt["iocs"][t]) - oos, set(pred[t])
            tp += len(g & p); fp += len(p - g - oos); fn += len(g - p)
    return tp, fp, fn


@pytest.mark.parametrize("opt", ["O0", "O2"])
def test_synthetic_decompiled(opt):
    files = sorted((ROOT / "data" / "decompiled" / f"angr-{opt}").glob("*.c"))
    if not files:
        pytest.skip("run pipeline/build_dataset.py first")
    tp, fp, fn = _score(files, ROOT / "synthetic_dataset" / "ground_truth")
    assert (fp, fn) == (0, 0)


@pytest.mark.parametrize("opt", ["O0", "O2"])
def test_redteam_in_scope(opt):
    files = sorted((ROOT / "redteam" / "evasion" / "decompiled" / f"angr-{opt}").glob("*.c"))
    if not files:
        pytest.skip("redteam set not built")
    tp, fp, fn = _score(files, ROOT / "redteam" / "evasion" / "ground_truth", in_scope_only=True)
    assert fp == 0
    assert fn <= 2          # E11 (XOR key 0x2e) is the known in-scope miss
