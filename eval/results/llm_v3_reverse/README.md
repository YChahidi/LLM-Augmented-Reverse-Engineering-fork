# LLM run v3 — LLM-first reverse engineering, clean prompt (iteration 2)

- **Code**: `171ea03` (merged in master as `1b38a5f`)
- **Where**: Google Colab, free T4 GPU, Ollama with a 16k context
- **Model**: `qwen2.5-coder:7b`, 1 run per sample, 20 decompiled samples (-O0)
- **Changes vs v2**: no evaluation values in the prompt examples (v2 leaked the E02/E11 keys),
  slimmer pass 2 + 420 s timeout, registry hive rule, native/case-insensitive registry keys

| Configuration | recall | precision | wrong IoCs |
|---|---|---|---|
| engine alone | 84.8 % | 100 % | 0 |
| commentator | 80.4 % | 100 % | 0 |
| LLM alone (pass 1) | 34.1 % | 68.2 % | 7 |
| LLM + tools (pass 2) | 65.9 % | 87.9 % | 4 |
| LLM + tools, verified | 65.9 % | 96.7 % | 1 |
| full system | 93.5 % | 97.7 % | 1 |

Decoding hypotheses confirmed: 16/18. Unsupported claims about the code: 2/520 (0.4 %).
Without the leaked keys the model still solves E11 and the E02 IP: it reads the keys in the code.

## What went wrong (addressed in v4)
- **A wrong IoC passed the verifier**: `10.9.1.1` (E03). The code does
  `strcat(ip, argc > 5 ? "10.9." : "203.0.")` then `strcat(ip, cond ? "1.1" : "113.73")`: the value
  is reachable on another execution path but is not the sample's C2. The "rebuilt from pieces"
  rule accepted any combination. v4: values built from branch-dependent pieces are reported as
  *possible*, never as confirmed IoCs.
- **E10 failed** (0/2 hypotheses confirmed, v2 succeeded) and the E02 domain was missed. The
  hypotheses were not saved, so the cause is unknown; v4 saves them and gives rejected
  hypotheses a second chance with the tool's reason.
- **E12 pass 1 timed out** (420 s): v4 caps generation at 2500 tokens.
- **E07**: the model again called the sample benign / LOW (static risk kept). v4 removes the
  injection text from what the model sees.
- One run per sample: E10 may be variance rather than regression.
