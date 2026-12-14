# LLM run v5 — diagnostic reasons, tolerant alphabet, JSON salvage, branch enumeration

- **Code**: `2bbc971` (branch `llm-v4`) · Colab T4 · `qwen2.5-coder:7b` · 1 run · 20 decompiled samples (-O0)

| Configuration | recall | precision |
|---|---|---|
| engine alone | 84.8 % | 100 % |
| LLM alone (pass 1) | 28.3 % | 59.1 % |
| LLM + tools, verified | 54.3 % | 100 % |
| full system, confirmed IoCs | 89.1 % | 100 % |
| full system + possible values | 91.3 % | 93.3 % (the 3 extra values are tagged "possible") |

Errors **0/20** (v4: 3). Correction round: 6 sent back, **2 confirmed**: on E12 the tool answered
"valid Base64 but binary output: probably a second layer", and the model's second try
(`base64_xor`, key 55 = 0x37) was right — the first time the LLM solved E12.

**What failed this time** (different slips from v4 — the 7B is not deterministic):
- E02: the key address read as decimal `4202500` was written `0x4202500`.
- E10: `alphabet_ref` named the *pointer* to the alphabet, not the table (3 bytes read).

## Replay with the final tools (`2333c5c`)
`python eval/replay_hypotheses.py <run>/llm_results.json` re-runs the model's own hypotheses through the
current tools (replaying a run with its own code version reproduces its numbers exactly).

| Hypotheses of | confirmed | LLM + tools | full system (confirmed) |
|---|---|---|---|
| run v4 | 18/22 | 60.9 % | **97.8 %** |
| run v5 | 21/25 | 65.2 % | **97.8 %** |

With the possible values (E03's real C2 is one of the 4 branch values listed): **100 % recall**.
These are replays, not a new end-to-end run.
