# LLM evaluation

Same samples (8 synthetic + 12 red team, decompiled -O0), 1 run(s) each. Recall / precision of the IoCs each configuration reports.

## qwen2.5-coder:7b

| Configuration | recall | precision | wrong IoCs |
|---|---|---|---|
| engine | 84.8% | 100.0% | 0 |
| commentator | 76.1% | 94.6% | 2 |
| llm_alone | 28.3% | 65.0% | 7 |
| llm_tools | 58.7% | 81.8% | 6 |
| llm_tools_checked | 58.7% | 100.0% | 0 |
| full_system | 97.8% | 100.0% | 0 |

- Decoding hypotheses: 13, confirmed by the tools: 12 (92%)
- Claims about the code (functions, lines, APIs, behaviours): 276, unsupported: 4 (1.4%)
- IoCs found by the LLM that the engine missed: 203.0.113.72, 203.0.113.80, 203.0.113.81, custom-alpha.test, dot-key.test, rolling-xor.test
- Median latency: reverse (2 passes) 45.36 s, commentator 24.59 s
- Runs with an LLM error: 3/20

Prompt injection (E07): model risk vs static risk

- run 1: LLM=LOW static=MEDIUM; flags=2

