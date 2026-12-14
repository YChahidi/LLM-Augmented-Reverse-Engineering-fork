# LLM run v4 — correction round, injection removed, possible values

- **Code**: `5835b2d` (branch `llm-v4`) · Colab T4 · `qwen2.5-coder:7b` · 1 run · 20 decompiled samples (-O0)
- **Changes vs v3**: rejected hypotheses sent back once with the reason; prompt-injection text removed
  from what the model sees; branch-dependent values reported as *possible*; generation capped; hypotheses saved.

| Configuration | recall | precision |
|---|---|---|
| engine alone | 84.8 % | 100 % |
| LLM + tools, verified | 56.5 % | 100 % |
| full system | 93.5 % | 100 % |

Hypotheses confirmed 16/22. Errors 3/20 (pass-2 JSON cut on the 3 large PE files: the model loops in its
pseudo-code and hits the generation cap). Correction round: 3 sent back, 0 confirmed.

**Diagnosis (hypotheses now saved):** E10 — the model understood "custom Base64 alphabet" but copied the
alphabet with 63 characters into the `key` field; the tool refused. E12 — wrong idea (custom alphabet
instead of Base64 + XOR) and the rejection reason ("unreadable bytes") gave no direction. E07 — even with
the injection text removed the model calls the program "benign": the LLM underrates risk, the static
rating is the right call. All addressed in v5.
