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
               "options": {"temperature": config.TEMPERATURE, "num_ctx": config.NUM_CTX,
                           "num_predict": config.MAX_OUTPUT_TOKENS}}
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
    # the server truncates prompts that exceed its context window without raising an error
    pe = raw.get("prompt_eval_count") or 0
    if pe and pe >= config.NUM_CTX - 8 or pe in (2048, 2049, 2050, 4096, 4097, 4098):
        metrics["truncated"] = True
        return {"ok": False, "error": f"prompt truncated by the server at {pe} tokens: start Ollama with "
                f"OLLAMA_CONTEXT_LENGTH={config.NUM_CTX}", "raw": text, "metrics": metrics}
    try:
        return {"ok": True, "data": json.loads(text), "raw": text, "metrics": metrics}
    except json.JSONDecodeError as e:
        salvaged = salvage_json(text)
        if salvaged is not None:
            metrics["salvaged"] = True                  # answer cut: complete fields kept
            return {"ok": True, "data": salvaged, "raw": text, "metrics": metrics}
        return {"ok": False, "error": f"invalid JSON from model: {e}", "raw": text, "metrics": metrics}


def salvage_json(text: str):
    """A long answer cut in the middle (generation cap, model looping in its pseudo-code):
    keep every top-level field that is complete. The fields that matter (IoCs, hypotheses)
    come before the pseudo-code in the requested schema."""
    depth, in_str, esc, cut = 0, False, False, None
    for i, c in enumerate(text):
        if in_str:
            if esc:
                esc = False
            elif c == "\\":
                esc = True
            elif c == '"':
                in_str = False
        elif c == '"':
            in_str = True
        elif c in "{[":
            depth += 1
        elif c in "}]":
            depth -= 1
        elif c == "," and depth == 1:
            cut = i
    if cut is None:
        return None
    try:
        obj = json.loads(text[:cut] + "}")
    except json.JSONDecodeError:
        return None
    return obj if isinstance(obj, dict) else None
