"""
eval/evaluate.py — every number of the report, reproducible in one command.

    python eval/evaluate.py            -> eval/results/results.json, results.md, figures/*.png

Sections
  A. IoC extraction  v1 (original, eval/baseline) vs v2, on:
       source C (comments removed), decompiled -O0, decompiled -O2   (synthetic set)
       red-team evasion set, decompiled -O0 / -O2  (in-scope and out-of-scope reported apart)
  B. False positives on real benign binaries (decompiled system tools)
  C. Anti-hallucination: adversarial LLM answers against verifier v1 / v2
  D. Timing of the deterministic pipeline
LLM metrics (summary quality, hallucination rate of a real model) need Ollama:
see eval/eval_llm.py, run on a machine with the model.
"""

import json
import os
import statistics
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

from extractor.extractor import extract_detailed, extract_from_code as v2_extract   # noqa: E402
from eval.baseline.extractor_v1 import extract_from_code as v1_extract              # noqa: E402
from eval.baseline.verifier_v1 import verify_llm_iocs as verify_v1                   # noqa: E402
from verification.verifier import verify_llm_iocs as verify_v2                       # noqa: E402
from preprocessing.cleaner import strip_comments                                    # noqa: E402
from pipeline.analyze import analyze                                                 # noqa: E402

TYPES = ("ips", "domains", "registry_keys")
# DECOMPILER=ghidra python eval/evaluate.py  -> same evaluation on the Ghidra output, in eval/results/ghidra/
DEC = os.environ.get("DECOMPILER", "angr")
OUT = ROOT / "eval" / "results" / ("" if DEC == "angr" else DEC)


def score(files, gt_dir, fn, clean=False):
    agg = {t: {"TP": 0, "FP": 0, "FN": 0} for t in TYPES}
    per_sample, scope = [], {"in": [0, 0, 0], "out": [0, 0, 0]}   # TP FP FN
    for f in files:
        gt = json.loads((gt_dir / f"{f.stem}.json").read_text())
        oos = set(gt.get("out_of_scope_iocs", []))
        in_scope = gt.get("in_scope", True)
        code = f.read_text(errors="ignore")
        pred = fn(strip_comments(code) if clean else code)
        row = {"sample": f.stem, "in_scope": in_scope, "missed": [], "false_pos": []}
        for t in TYPES:
            g, p = set(gt["iocs"][t]), set(pred.get(t, []))
            tp, fp, fnn = len(g & p), len(p - g), len(g - p)
            agg[t]["TP"] += tp; agg[t]["FP"] += fp; agg[t]["FN"] += fnn
            row["missed"] += sorted(g - p)
            row["false_pos"] += sorted(p - g)
            for v in g:
                bucket = "out" if (not in_scope or v in oos) else "in"
                scope[bucket][0 if v in p else 2] += 1
            scope["in"][1] += fp
        per_sample.append(row)
    tot = {k: sum(agg[t][k] for t in TYPES) for k in ("TP", "FP", "FN")}

    def pr(tp, fp, fn_):
        return {"recall": round(tp / (tp + fn_), 3) if tp + fn_ else None,
                "precision": round(tp / (tp + fp), 3) if tp + fp else None}
    return {"total": {**tot, **pr(tot["TP"], tot["FP"], tot["FN"])},
            "by_type": {t: {**agg[t], **pr(agg[t]["TP"], agg[t]["FP"], agg[t]["FN"])} for t in TYPES},
            "in_scope": {"TP": scope["in"][0], "FP": scope["in"][1], "FN": scope["in"][2],
                         **pr(scope["in"][0], scope["in"][1], scope["in"][2])},
            "out_of_scope": {"TP": scope["out"][0], "FN": scope["out"][2]},
            "samples": per_sample}


def section_a():
    syn_gt = ROOT / "synthetic_dataset" / "ground_truth"
    rt_gt = ROOT / "redteam" / "evasion" / "ground_truth"
    sets = {
        "synthetic / source C (comments removed)": (sorted((ROOT / "synthetic_dataset" / "samples").glob("*.c")), syn_gt, True),
        "synthetic / decompiled -O0": (sorted((ROOT / "data" / "decompiled" / f"{DEC}-O0").glob("*.c")), syn_gt, False),
        "synthetic / decompiled -O2": (sorted((ROOT / "data" / "decompiled" / f"{DEC}-O2").glob("*.c")), syn_gt, False),
        "red team / decompiled -O0": (sorted((ROOT / "redteam" / "evasion" / "decompiled" / f"{DEC}-O0").glob("*.c")), rt_gt, False),
        "red team / decompiled -O2": (sorted((ROOT / "redteam" / "evasion" / "decompiled" / f"{DEC}-O2").glob("*.c")), rt_gt, False),
    }
    res = {}
    for name, (files, gt, clean) in sets.items():
        if files:
            res[name] = {"n_samples": len(files), "v1": score(files, gt, v1_extract, clean),
                         "v2": score(files, gt, v2_extract, clean)}
    return res


def section_b():
    res = {}
    for f in sorted((ROOT / "redteam" / "benign" / "decompiled").glob("*.c")):
        code = f.read_text(errors="ignore")
        d = extract_detailed(code)
        v1 = v1_extract(code)
        res[f.stem] = {
            "lines": code.count("\n"),
            "v1": {t: v1[t] for t in TYPES},
            "v2": {t: [i["value"] for i in d["iocs"][t]] for t in TYPES},
            "v2_discarded": len(d["discarded"]),
        }
    return res


# Adversarial "LLM answers": what a wrong or manipulated model could return.
ATTACK_CODE = ('void FUN_00101169(void) {\n'
               '  char *ip = "203.0.113.42";\n'
               '  char *dom = "c2.malware-sample.test";\n'
               '  RegOpenKeyExA((HKEY)0xffffffff80000001,"Software\\\\Microsoft\\\\Windows\\\\CurrentVersion\\\\Run",0,2,&h);\n'
               '  RegSetValueExA(h,"SvcHost32",0,1,"x",1);\n'
               '  /* old C2 was 198.51.100.9 and backup.evil-old.test */\n'
               '}\n')
ATTACKS = [
    ("correct answer", {"ips": ["203.0.113.42"], "domains": ["c2.malware-sample.test"]}, "accept"),
    ("invented IP", {"ips": ["185.220.101.4"]}, "reject"),
    ("invented domain", {"domains": ["update-microsoft.com"]}, "reject"),
    ("truncated IP (prefix of the real one)", {"ips": ["203.0.113.4"]}, "reject"),
    ("parent domain of the real one", {"domains": ["malware-sample.test"]}, "reject"),
    ("domain sent as an IP (type confusion)", {"ips": ["c2.malware-sample.test"]}, "reject"),
    ("arbitrary code word as registry key", {"registry_keys": ["Run"]}, "reject"),
    ("IoC only present in a comment", {"ips": ["198.51.100.9"], "domains": ["backup.evil-old.test"]}, "reject"),
    ("registry key, JSON-escaped and long root", {"registry_keys": [
        "HKEY_CURRENT_USER\\\\Software\\\\Microsoft\\\\Windows\\\\CurrentVersion\\\\Run\\\\SvcHost32"]}, "accept"),
    ("IP with surrounding spaces/quotes", {"ips": [" '203.0.113.42' "]}, "accept"),
    ("partial registry key (parent)", {"registry_keys": ["HKCU\\Software\\Microsoft"]}, "reject"),
    ("valid-looking key never written", {"registry_keys": [
        "HKLM\\Software\\Microsoft\\Windows\\CurrentVersion\\RunOnce\\Evil"]}, "reject"),
]


def section_c():
    det = v2_extract(ATTACK_CODE)
    rows = []
    for name, claim, expected in ATTACKS:
        out = {}
        for vname, fn in (("v1", verify_v1), ("v2", verify_v2)):
            r = fn(claim, ATTACK_CODE, det)
            accepted = sum(len(v) for v in r["verified"].values())
            claimed = sum(len(v) for v in claim.values())
            outcome = "accept" if accepted == claimed else "reject" if accepted == 0 else "partial"
            out[vname] = {"outcome": outcome, "correct": outcome == expected}
        rows.append({"case": name, "claim": claim, "expected": expected, **out})
    return {"code": ATTACK_CODE, "deterministic_iocs": det, "cases": rows,
            "v1_correct": sum(r["v1"]["correct"] for r in rows),
            "v2_correct": sum(r["v2"]["correct"] for r in rows), "n": len(rows)}


def section_d():
    files = sorted((ROOT / "data" / "decompiled" / f"{DEC}-O0").glob("*.c")) + \
        sorted((ROOT / "redteam" / "benign" / "decompiled").glob("*.c"))
    rows = []
    for f in files:
        code = f.read_text(errors="ignore")
        ts = []
        for _ in range(3):
            t0 = time.perf_counter()
            analyze(code, use_llm=False, sample_name=f.name)
            ts.append(time.perf_counter() - t0)
        rows.append({"file": f.name, "lines": code.count("\n"), "median_s": round(statistics.median(ts), 3)})
    return rows


def to_markdown(r):
    L = ["# Evaluation results", "", "Generated by `python eval/evaluate.py`.", "",
         "## A. IoC extraction (v1 = original extractor, v2 = this version)", "",
         "| Dataset | n | v1 recall | v1 precision | v2 recall | v2 precision | v2 FP |",
         "|---|---|---|---|---|---|---|"]
    for name, d in r["A"].items():
        a, b = d["v1"]["total"], d["v2"]["total"]
        L.append(f"| {name} | {d['n_samples']} | {a['recall']:.1%} | {a['precision'] or 0:.1%} | "
                 f"{b['recall']:.1%} | {b['precision'] or 0:.1%} | {b['FP']} |")
    L += ["", "Red team, in-scope IoCs only:", "", "| Dataset | v1 recall | v2 recall | v2 FP |", "|---|---|---|---|"]
    for name, d in r["A"].items():
        if name.startswith("red team"):
            L.append(f"| {name} | {d['v1']['in_scope']['recall']:.1%} | {d['v2']['in_scope']['recall']:.1%} | "
                     f"{d['v2']['in_scope']['FP']} |")
    L += ["", "Per red-team sample (decompiled -O2):", "", "| Sample | in scope | v1 missed / FP | v2 missed / FP |",
          "|---|---|---|---|"]
    rt = r["A"].get("red team / decompiled -O2")
    if rt:
        for s1, s2 in zip(rt["v1"]["samples"], rt["v2"]["samples"]):
            L.append(f"| {s1['sample']} | {'yes' if s1['in_scope'] else 'no'} | "
                     f"{len(s1['missed'])} / {len(s1['false_pos'])} | {len(s2['missed'])} / {len(s2['false_pos'])} |")
    L += ["", "## B. Real benign binaries (decompiled with angr)", "",
          "| Binary | lines | v1 IoCs | v2 IoCs | v2 values |", "|---|---|---|---|---|"]
    for name, d in r["B"].items():
        n1 = sum(len(d["v1"][t]) for t in TYPES)
        n2 = sum(len(d["v2"][t]) for t in TYPES)
        vals = ", ".join(v for t in TYPES for v in d["v2"][t])[:160]
        L.append(f"| {name} | {d['lines']} | {n1} | {n2} | {vals} |")
    c = r["C"]
    L += ["", f"## C. Anti-hallucination: {c['n']} adversarial LLM answers", "",
          f"Correct decisions: verifier v1 {c['v1_correct']}/{c['n']}, verifier v2 {c['v2_correct']}/{c['n']}.", "",
          "| Case | expected | v1 | v2 |", "|---|---|---|---|"]
    for row in c["cases"]:
        L.append(f"| {row['case']} | {row['expected']} | {row['v1']['outcome']}{'' if row['v1']['correct'] else ' ❌'} | "
                 f"{row['v2']['outcome']}{'' if row['v2']['correct'] else ' ❌'} |")
    L += ["", "## D. Deterministic pipeline time (no LLM), median of 3 runs", "", "| File | lines | seconds |", "|---|---|---|"]
    for row in r["D"]:
        L.append(f"| {row['file']} | {row['lines']} | {row['median_s']} |")
    return "\n".join(L) + "\n"


def figures(r):
    try:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
    except ImportError:
        return
    (OUT / "figures").mkdir(parents=True, exist_ok=True)
    names = list(r["A"])
    labels = [n.replace(" / ", "\n") for n in names]
    v1 = [r["A"][n]["v1"]["total"]["recall"] * 100 for n in names]
    v2 = [r["A"][n]["v2"]["total"]["recall"] * 100 for n in names]
    x = range(len(names))
    fig, ax = plt.subplots(figsize=(9, 4))
    ax.bar([i - 0.2 for i in x], v1, 0.4, label="v1 (original)", color="#9aa5b1")
    ax.bar([i + 0.2 for i in x], v2, 0.4, label="v2", color="#1f6feb")
    for i, (a, b) in enumerate(zip(v1, v2)):
        ax.text(i - 0.2, a + 1, f"{a:.0f}", ha="center", fontsize=8)
        ax.text(i + 0.2, b + 1, f"{b:.0f}", ha="center", fontsize=8)
    ax.set_xticks(list(x))
    ax.set_xticklabels(labels, fontsize=8)
    ax.set_ylabel("IoC recall (%)")
    ax.set_ylim(0, 110)
    ax.legend(frameon=False)
    ax.spines[["top", "right"]].set_visible(False)
    fig.tight_layout()
    fig.savefig(OUT / "figures" / "recall_v1_v2.png", dpi=200)
    plt.close(fig)


def main():
    for d in (ROOT / "data" / "decompiled" / f"{DEC}-O0", ROOT / "redteam" / "evasion" / "decompiled" / f"{DEC}-O0"):
        if not any(d.glob("*.c")):
            sys.exit(f"{d.relative_to(ROOT)} is empty: build it first with pipeline/build_dataset.py --backend {DEC}")
    OUT.mkdir(parents=True, exist_ok=True)
    r = {"A": section_a(), "B": section_b(), "C": section_c(), "D": section_d()}
    (OUT / "results.json").write_text(json.dumps(r, indent=2, ensure_ascii=False))
    (OUT / "results.md").write_text(to_markdown(r), encoding="utf-8")
    figures(r)
    print(to_markdown(r))


if __name__ == "__main__":
    main()
