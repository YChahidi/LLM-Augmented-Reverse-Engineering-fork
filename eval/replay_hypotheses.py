"""
eval/replay_hypotheses.py — re-run the decoding hypotheses an LLM run produced through the
CURRENT tools, without calling the LLM again.

Used to check a tool change before spending a GPU run on it: replaying run v4 with the
tools of v4 reproduces run v4's numbers exactly, so any difference comes from the tools.

    python eval/replay_hypotheses.py eval/results/llm_v5_reverse/llm_results.json

Assumption (checked on run v4: 24/24): when a tool confirms a decoded value, the model
reports it in pass 2, so a newly confirmed ground-truth value counts as found.
"""

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

from llm.tools import run_tools                     # noqa: E402
from verification.verifier import normalize          # noqa: E402

T = ("ips", "domains", "registry_keys")
SETS = {"sample": ("data/decompiled/angr-O0", "synthetic_dataset/ground_truth"),
        "E": ("redteam/evasion/decompiled/angr-O0", "redteam/evasion/ground_truth")}


def main(path):
    rows = json.loads(Path(path).read_text())
    conf = n = tp_tools = tp_full = gt_total = 0
    for r in rows:
        if "tool_results" not in r:
            sys.exit("this run did not save its hypotheses (runs v4 and later do)")
        d, g = SETS["sample" if r["sample"].startswith("sample") else "E"]
        code = (ROOT / d / f"{r['sample']}.c").read_text()
        gt = json.loads((ROOT / g / f"{r['sample']}.json").read_text())["iocs"]
        gts = {normalize(t, v).lower() for t in T for v in gt[t]}
        gt_total += len(gts)
        res = run_tools([t["hypothesis"] for t in r["tool_results"]], code)
        n += len(res)
        conf += sum(x["status"] == "confirmed" for x in res)
        new = {normalize(t, v).lower() for x in res if x["status"] == "confirmed" for t in T for v in x["iocs"].get(t, [])}
        old_tools = {v.lower() for v in (r["scores"].get("llm_tools_checked") or {}).get("found", [])}
        old_full = {v.lower() for v in r["scores"]["full_system"]["found"]}
        tp_tools += len(old_tools | (new & gts))
        tp_full += len(old_full | (new & gts))
        for x, old in zip(res, r["tool_results"]):
            if x["status"] != old["status"]:
                print(f"  {r['sample']}: {old['status']} -> {x['status']} {x['decoded'][:1]}")
    print(f"hypotheses confirmed {conf}/{n} | LLM+tools recall {tp_tools}/{gt_total} = {tp_tools / gt_total:.1%} "
          f"| full system (confirmed) {tp_full}/{gt_total} = {tp_full / gt_total:.1%}")


if __name__ == "__main__":
    main(sys.argv[1])
