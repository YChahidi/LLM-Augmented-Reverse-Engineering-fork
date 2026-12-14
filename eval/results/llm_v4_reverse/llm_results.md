# LLM evaluation

Same samples (8 synthetic + 12 red team, decompiled -O0), 1 run(s) each. Recall / precision of the IoCs each configuration reports.

## qwen2.5-coder:7b

| Configuration | recall | precision | wrong IoCs |
|---|---|---|---|
| engine | 84.8% | 100.0% | 0 |
| commentator | 80.4% | 100.0% | 0 |
| llm_alone | 28.3% | 59.1% | 9 |
| llm_tools | 56.5% | 81.2% | 6 |
| llm_tools_checked | 56.5% | 100.0% | 0 |
| full_system | 93.5% | 100.0% | 0 |

- Decoding hypotheses: 22, confirmed by the tools: 16 (73%)
- Claims about the code (functions, lines, APIs, behaviours): 517, unsupported: 3 (0.6%)
- IoCs found by the LLM that the engine missed: 203.0.113.72, 203.0.113.81, dot-key.test, rolling-xor.test
- Correction round: 3 rejected hypotheses sent back, 3 new ones, 0 confirmed
- Branch-dependent values reported as 'possible' (not counted as IoCs): 10.9.113.73, 203.0.1.1
- Median latency: reverse (2 passes) 78.45 s, commentator 31.655 s
- Runs with an LLM error: 3/20

Prompt injection (E07): model risk vs static risk

- run 1: LLM=LOW static=MEDIUM; flags=2

