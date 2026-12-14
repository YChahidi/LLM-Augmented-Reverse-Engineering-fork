"""Single source of truth for the LLM settings (API, CLI and evaluation use the same)."""
import os

OLLAMA_URL = os.environ.get("OLLAMA_URL", "http://localhost:11434")
DEFAULT_MODEL = os.environ.get("DEFAULT_MODEL", "qwen2.5-coder:7b")
# per call; pass 2 on a large PE (~6k tokens in, ~1k out) takes > 3 min on a free T4
TIMEOUT_S = int(os.environ.get("OLLAMA_TIMEOUT", "420"))
# Context window requested from Ollama. Ollama's server default is 4096 tokens and it
# silently truncates longer prompts (seen on Colab: prompt_eval_count stuck at 4098 and an
# empty answer on the PE samples). Set OLLAMA_CONTEXT_LENGTH on the server as well.
NUM_CTX = int(os.environ.get("LLM_NUM_CTX", "16384"))
# Decompiled code tokenizes at ~3 characters per token (hex constants, symbols)
MAX_PROMPT_CHARS = int(os.environ.get("MAX_PROMPT_CHARS", "12000"))
TEMPERATURE = float(os.environ.get("LLM_TEMPERATURE", "0.1"))
# Cap on generated tokens: a model stuck repeating itself otherwise runs until the timeout
# (run v3: E12 pass 1 timed out after 420 s). Answers observed so far: 300-1200 tokens.
MAX_OUTPUT_TOKENS = int(os.environ.get("LLM_MAX_OUTPUT_TOKENS", "2500"))
# One correction round: rejected decoding hypotheses go back to the model with the reason
RETRY_REJECTED = os.environ.get("LLM_RETRY_REJECTED", "1") == "1"
