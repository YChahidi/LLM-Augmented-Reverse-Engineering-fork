# LLM run v2 — LLM-first reverse engineering (iteration 1)

- **Code**: branch `finish-project` at `edb0c24` (mode `both`: engine, commentator, LLM alone, LLM + tools, full system)
- **Where**: Google Colab, free T4 GPU, Ollama with a 16k context
- **Model**: `qwen2.5-coder:7b`, 1 run per sample, 20 decompiled samples (-O0)

| Configuration | recall | precision | wrong IoCs |
|---|---|---|---|
| engine alone | 84.8 % | 100 % | 0 |
| commentator | 76.1 % | 94.6 % | 2 |
| LLM alone (pass 1) | 28.3 % | 65.0 % | 7 |
| LLM + tools (pass 2) | 58.7 % | 81.8 % | 6 |
| LLM + tools, verified | 58.7 % | 100 % | 0 |
| full system | 97.8 % | 100 % | 0 |

Decoding hypotheses confirmed by the tools: 12/13. Unsupported claims about the code: 4/276.
IoCs found by the LLM that the engine missed: E02 (2), E10 (2), E11 (2).

## Caveats — read before quoting these numbers
1. **Test data leaked into the prompt.** The examples in the pass-1 prompt contained values of
   the evaluation set: the E02 key `"k3y"` and its address `4202500 = 0x402004`, the E11 key
   `46 / 0x2e`, the buffer symbol `g_404010`. The E02 and E11 successes may partly come from
   that. E10 (custom Base64 alphabet) is not affected. Fixed for v3 (neutral placeholders).
2. **The 4 unsupported claims all cite `sub_401149`**, the function name used as an example in
   the prompt: the model copied the example. Fixed for v3.
3. **3/20 runs hit a pass-2 timeout** (180 s) on the large PE files; the pipeline fell back on
   pass 1 + tool results. v3: pass 2 resends only the functions the model pointed at, 420 s timeout.
4. Registry keys were given without hive (`Software\...\Run`) or in native form
   (`\Registry\Machine\...`) and rejected. v3: prompt rule + native form normalised.
5. One run per sample: no variance estimate.
