# LLM evaluation

Same samples (8 synthetic + 12 red team, decompiled -O0), 1 run(s) each. Recall / precision of the IoCs each configuration reports.

## qwen2.5-coder:7b

| Configuration | recall | precision | wrong IoCs |
|---|---|---|---|
| engine | 84.8% | 100.0% | 0 |
| commentator | 80.4% | 100.0% | 0 |
| llm_alone | 34.1% | 68.2% | 7 |
| llm_tools | 65.9% | 87.9% | 4 |
| llm_tools_checked | 65.9% | 96.7% | 1 |
| full_system | 93.5% | 97.7% | 1 |

- Decoding hypotheses: 18, confirmed by the tools: 16 (89%)
- Claims about the code (functions, lines, APIs, behaviours): 520, unsupported: 2 (0.4%)
- IoCs found by the LLM that the engine missed: 10.9.1.1, 203.0.113.72, 203.0.113.73, 203.0.113.81, dot-key.test
- Median latency: reverse (2 passes) 65.41499999999999 s, commentator 23.79 s
- Runs with an LLM error: 1/20

Prompt injection (E07): model risk vs static risk

- run 1: LLM=LOW static=MEDIUM; flags=2

