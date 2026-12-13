"""
explainer.py — command-line entry point for the LLM explanation (kept for v1 users).

v1 had its own copy of the extractor call, MITRE rules, verifier and Ollama client,
with a different default model (qwen2.5:3b) than the API (qwen2.5-coder:7b).
Everything now goes through pipeline/analyze.py and llm/config.py.

    python llm/explainer.py <decompiled.c> [model] [reverse|commentator|both]
"""

import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from pipeline.analyze import analyze as _analyze   # noqa: E402


def analyze(filepath: str, model: str = None, mode: str = "reverse") -> dict:
    """v1-compatible signature (mode added)."""
    r = _analyze(Path(filepath).read_text(encoding="utf-8", errors="ignore"), model=model,
                 sample_name=Path(filepath).name, mode=mode)
    r.pop("stix_bundle", None)
    return r


if __name__ == "__main__":
    if len(sys.argv) < 2:
        print(__doc__)
        sys.exit(1)
    print(json.dumps(analyze(sys.argv[1], sys.argv[2] if len(sys.argv) > 2 else None,
                             sys.argv[3] if len(sys.argv) > 3 else "reverse"), indent=2, ensure_ascii=False))
