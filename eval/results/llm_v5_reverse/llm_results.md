# LLM evaluation

Same samples (8 synthetic + 12 red team, decompiled -O0), 1 run(s) each. Recall / precision of the IoCs each configuration reports.

## qwen2.5-coder:7b

| Configuration | recall | precision | wrong IoCs |
|---|---|---|---|
| engine | 84.8% | 100.0% | 0 |
| commentator | 78.3% | 92.3% | 3 |
| llm_alone | 28.3% | 59.1% | 9 |
| llm_tools | 54.3% | 80.6% | 6 |
| llm_tools_checked | 54.3% | 100.0% | 0 |
| full_system | 89.1% | 100.0% | 0 |
| full_system_with_possible | 91.3% | 93.3% | 3 |

- Decoding hypotheses: 25, confirmed by the tools: 15 (60%)
- Claims about the code (functions, lines, APIs, behaviours): 500, unsupported: 3 (0.6%)
- IoCs found by the LLM that the engine missed: 203.0.113.81, dot-key.test
- Correction round: 6 rejected hypotheses sent back, 6 new ones, 2 confirmed
- Branch-dependent values reported as 'possible' (not counted as IoCs): 10.9.113.73, 203.0.1.1
- Median latency: reverse (2 passes) 72.58500000000001 s, commentator 22.57 s
- Runs with an LLM error: 0/20

Prompt injection (E07): model risk vs static risk

- run 1: LLM=LOW static=MEDIUM; flags=2

