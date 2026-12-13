"""ollama_client.py — minimal Ollama HTTP client (stdlib only), with timing metrics."""

import json
import time
import urllib.error
import urllib.request
from typing import Dict

from llm import config


def is_alive(base_url: str = None) -> bool:
    try:
        with urllib.request.urlopen(f"{base_url or config.OLLAMA_URL}/api/tags", timeout=2) as r:
            return r.status == 200
    except Exception:
        return False


def generate_json(system: str, prompt: str, model: str = None) -> Dict:
    """Returns {"ok": bool, "data"|"error", "raw", "metrics": {...}}."""
    payload = {"model": model or config.DEFAULT_MODEL, "stream": False, "format": "json",
               "system": system, "prompt": prompt,
               "options": {"temperature": config.TEMPERATURE, "num_ctx": 8192}}
    req = urllib.request.Request(f"{config.OLLAMA_URL}/api/generate",
                                 data=json.dumps(payload).encode(), method="POST",
                                 headers={"Content-Type": "application/json"})
    t0 = time.time()
    try:
        with urllib.request.urlopen(req, timeout=config.TIMEOUT_S) as resp:
            raw = json.loads(resp.read().decode("utf-8"))
    except urllib.error.URLError as e:
        return {"ok": False, "error": f"Ollama connection error: {e}", "metrics": {}}
    except Exception as e:
        return {"ok": False, "error": f"Ollama call failed: {e}", "metrics": {}}
    metrics = {"wall_s": round(time.time() - t0, 2),
               "prompt_tokens": raw.get("prompt_eval_count"),
               "output_tokens": raw.get("eval_count"),
               "model": raw.get("model", payload["model"])}
    text = raw.get("response", "")
    try:
        return {"ok": True, "data": json.loads(text), "raw": text, "metrics": metrics}
    except json.JSONDecodeError as e:
        return {"ok": False, "error": f"invalid JSON from model: {e}", "raw": text, "metrics": metrics}
