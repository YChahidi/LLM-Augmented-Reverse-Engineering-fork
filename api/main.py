"""
api/main.py — FastAPI backend for LLM-Augmented Reverse Engineering.

All the analysis logic lives in pipeline/analyze.py; this file only exposes it.
The response keeps the v1 fields (iocs, mitre_mapping, llm_analysis, stix_bundle)
and adds evidence, decoded strings, verification details, risk and timing.
"""

import sys
from pathlib import Path
from typing import Any, Dict, List, Optional

from fastapi import FastAPI, HTTPException
from fastapi.middleware.cors import CORSMiddleware
from pydantic import BaseModel, Field

PROJECT_ROOT = Path(__file__).resolve().parent.parent
if str(PROJECT_ROOT) not in sys.path:
    sys.path.insert(0, str(PROJECT_ROOT))

from llm import config, ollama_client          # noqa: E402
from pipeline.analyze import analyze           # noqa: E402

OLLAMA_URL = config.OLLAMA_URL
DEFAULT_MODEL = config.DEFAULT_MODEL
SAMPLE_DIRS = {
    "source": PROJECT_ROOT / "synthetic_dataset" / "samples",
    "decompiled": PROJECT_ROOT / "data" / "decompiled",
    "redteam": PROJECT_ROOT / "redteam" / "evasion" / "decompiled",
}

app = FastAPI(
    title="LLM-Augmented Reverse Engineering API",
    description="Deterministic IoC extraction with evidence, LLM explanation, anti-hallucination "
                "verification, ATT&CK mapping and STIX 2.1 export for decompiled code.",
    version="3.0.0",
)
# Only the local dashboard may call the API from a browser (override with ALLOWED_ORIGINS="a,b")
import os  # noqa: E402
ALLOWED_ORIGINS = os.environ.get("ALLOWED_ORIGINS", "http://localhost:8501,http://127.0.0.1:8501").split(",")
app.add_middleware(CORSMiddleware, allow_origins=ALLOWED_ORIGINS, allow_methods=["GET", "POST"], allow_headers=["*"])


class AnalyzeRequest(BaseModel):
    code: str = Field(..., description="Decompiled pseudo-C (optionally with the data appendix)")
    model: Optional[str] = Field(default=DEFAULT_MODEL, description="Ollama model name")
    sample_name: Optional[str] = Field(default="decompiled_sample.c")
    skip_llm: Optional[bool] = Field(default=False, description="Deterministic analysis only")
    mode: Optional[str] = Field(default="reverse", description="reverse (LLM does the RE, 2 passes + tools) | "
                                                                "commentator (LLM explains the engine's facts) | both")


class IocResponse(BaseModel):
    ip_addresses: List[str]
    domains: List[str]
    registry_keys: List[str]


class MitreItem(BaseModel):
    id: str
    technique: str
    behavior: str
    url: Optional[str] = None
    evidence_lines: List[int] = []


class LlmAnalysis(BaseModel):
    summary: str
    attack_logic: Optional[str] = None
    pseudo_code: Optional[str] = None
    risk_level: str
    suspicious_functions: Optional[List[str]] = []
    functions: List[Dict[str, Any]] = []
    notes: Optional[str] = None
    hallucination_flags: List[str]
    model_used: str
    ollama_online: bool


class AnalyzeResponse(BaseModel):
    sample_name: str
    iocs: IocResponse
    iocs_final: Dict[str, Any]
    ioc_evidence: Dict[str, Any]
    decoded_strings: List[Dict[str, Any]]
    discarded_candidates: List[Dict[str, Any]]
    mitre_mapping: List[MitreItem]
    risk: Dict[str, Any]
    llm_analysis: LlmAnalysis
    llm_meta: Dict[str, Any]
    verification: Optional[Dict[str, Any]]
    claims: Optional[Dict[str, Any]]
    reverse: Optional[Dict[str, Any]]
    commentator: Optional[Dict[str, Any]]
    timing: Dict[str, Any]
    stix_bundle: Dict[str, Any]


def check_ollama_alive(base_url: str = OLLAMA_URL) -> bool:   # kept for v1 callers
    return ollama_client.is_alive(base_url)


@app.get("/health", tags=["System"])
def health_check():
    return {"status": "healthy", "service": "LLM-Augmented Reverse Engineering API", "version": "3.0.0",
            "ollama_connected": ollama_client.is_alive(), "ollama_endpoint": OLLAMA_URL,
            "default_model": DEFAULT_MODEL}


def _sample_files():
    out = []
    for kind, d in SAMPLE_DIRS.items():
        if d.exists():
            for f in sorted(d.rglob("*.c")):
                out.append((kind, f))
    return out


@app.get("/samples", tags=["Dataset"])
def list_samples():
    files = _sample_files()
    return {"count": len(files),
            "samples": [{"name": str(f.relative_to(SAMPLE_DIRS[k])), "kind": k,
                         "size_bytes": f.stat().st_size} for k, f in files]}


@app.get("/samples/{kind}/{sample_path:path}", tags=["Dataset"])
def get_sample_content(kind: str, sample_path: str):
    base = SAMPLE_DIRS.get(kind)
    if base is None:
        raise HTTPException(status_code=404, detail=f"Unknown sample kind '{kind}'.")
    f = (base / sample_path).resolve()
    if base.resolve() not in f.parents or not f.is_file():     # no path traversal
        raise HTTPException(status_code=404, detail="Sample not found.")
    return {"sample_name": sample_path, "kind": kind, "code": f.read_text(encoding="utf-8", errors="ignore")}


@app.post("/analyze", response_model=AnalyzeResponse, tags=["Analysis"])
def analyze_code(req: AnalyzeRequest):
    code = req.code.strip()
    if not code:
        raise HTTPException(status_code=400, detail="Code payload cannot be empty.")
    if len(code) > 5_000_000:
        raise HTTPException(status_code=413, detail="Code payload too large (5 MB max).")
    r = analyze(code, model=req.model, use_llm=not req.skip_llm,
                sample_name=req.sample_name or "decompiled_sample.c", mode=req.mode or "reverse")
    ex, meta = r["explanation"], r["llm"]
    flags = (r["verification"] or {}).get("hallucination_flags", []) + r["risk"]["flags"]
    used = (f"{meta['model']} ({meta['mode']})" if meta["used"]
            else f"deterministic only ({meta['error'] or 'LLM skipped'})")
    return AnalyzeResponse(
        sample_name=r["sample_name"],
        iocs=IocResponse(ip_addresses=r["iocs_simple"]["ips"], domains=r["iocs_simple"]["domains"],
                         registry_keys=r["iocs_simple"]["registry_keys"]),
        iocs_final=r["iocs_final"],
        ioc_evidence=r["iocs"],
        decoded_strings=r["decoded_strings"],
        discarded_candidates=r["discarded_candidates"],
        mitre_mapping=[MitreItem(**m) for m in r["mitre"]],
        risk=r["risk"],
        llm_analysis=LlmAnalysis(summary=ex["summary"] or "Analysis complete.", attack_logic=ex["attack_logic"],
                                 pseudo_code=ex["pseudo_code"], risk_level=r["risk"]["final"],
                                 suspicious_functions=ex["suspicious_apis"], functions=ex["functions"],
                                 notes=ex["notes"], hallucination_flags=flags, model_used=used,
                                 ollama_online=ollama_client.is_alive()),
        llm_meta={k: v for k, v in meta.items()},
        verification=r["verification"],
        claims=r["claims"],
        reverse=r["reverse"],
        commentator=r["commentator"],
        timing=r["timing"],
        stix_bundle=r["stix_bundle"],
    )
