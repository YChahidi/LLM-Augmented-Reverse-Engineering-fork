"""Single source of truth for the LLM settings (API, CLI and evaluation use the same)."""
import os

OLLAMA_URL = os.environ.get("OLLAMA_URL", "http://localhost:11434")
DEFAULT_MODEL = os.environ.get("DEFAULT_MODEL", "qwen2.5-coder:7b")
TIMEOUT_S = int(os.environ.get("OLLAMA_TIMEOUT", "180"))
# ~4 chars per token; qwen2.5-coder:7b is served with an 8k context by default in Ollama
MAX_PROMPT_CHARS = int(os.environ.get("MAX_PROMPT_CHARS", "16000"))
TEMPERATURE = float(os.environ.get("LLM_TEMPERATURE", "0.1"))
