# 🔬 LLM-Augmented Reverse Engineering

> Assistant d'aide au reverse engineering de code malveillant décompilé :
> explication sémantique et extraction automatique d'IoCs

[![Python](https://img.shields.io/badge/Python-3.10+-3776AB?logo=python&logoColor=white)](https://python.org)
[![FastAPI](https://img.shields.io/badge/FastAPI-0.100+-009688?logo=fastapi&logoColor=white)](https://fastapi.tiangolo.com)
[![Ollama](https://img.shields.io/badge/Ollama-qwen2.5--coder:7b-black?logo=ollama)](https://ollama.com)
[![Streamlit](https://img.shields.io/badge/Streamlit-1.30+-FF4B4B?logo=streamlit&logoColor=white)](https://streamlit.io)
[![Docker](https://img.shields.io/badge/Docker-ready-2496ED?logo=docker&logoColor=white)](https://docker.com)
[![License](https://img.shields.io/badge/License-Academic-yellow)]()

---

## 📋 Table of Contents

- [Overview](#-overview)
- [Problem Statement](#-problem-statement)
- [Architecture](#-architecture)
- [Features](#-features)
- [Tech Stack](#-tech-stack)
- [Project Structure](#-project-structure)
- [Getting Started](#-getting-started)
  - [Prerequisites](#prerequisites)
  - [Installation](#installation)
  - [Running with Docker](#running-with-docker)
  - [Running Locally](#running-locally)
- [Usage](#-usage)
  - [API](#api)
  - [Web Interface](#web-interface)
- [Livrables (Classroom)](#-livrables-classroom)
- [Dataset](#-dataset)
- [MITRE ATT&CK Mapping](#-mitre-attck-mapping)
- [Evaluation](#-evaluation)
- [Team & Roles](#-team--roles)
- [Roadmap](#-roadmap)
- [Security Considerations](#-security-considerations)
- [References](#-references)

---

## 🧠 Overview

**LLM-Augmented Reverse Engineering** is a tool designed to assist SOC analysts and CERT teams in analyzing decompiled malware. It combines **deterministic extraction** with **LLM-powered semantic analysis** to:

1. **Reverse-engineer with the LLM**: it reads the raw decompiled code, explains every function, and states how each obfuscated buffer is encoded; deterministic tools apply its hypotheses to the real bytes
2. **Extract IoCs** (IP addresses, domains, registry keys): what the LLM recovers + a deterministic engine as safety net (100% of hard-coded IoCs required)
3. **Block hallucinations**: every IoC and every statement about functions, lines, APIs and behaviours is checked against the code
4. **Map behaviors** to the MITRE ATT&CK framework automatically
5. **Export results** in JSON and STIX formats for SIEM/MISP integration

---

## 🎯 Problem Statement

Reverse engineering a malware sample takes **hours of manual work** and requires rare expertise. SOC/CERT teams receive more samples than they can analyze — IoCs reach defense teams too late, extending the exposure window.

**How can we use a code-specialized LLM to accelerate understanding of decompiled code and automatically extract reliable IoCs, without producing hallucinated information?**

---

## 🏗 Architecture

The LLM is the reverse engineer; the deterministic code is its toolbox and its referee.

```
 binary ──► compile/strip ──► decompiler (Ghidra / angr) ──► pseudo-C + data appendix (memory map)
                                                                    │
         ┌──────────────────────────────────────────────────────────┼─────────────────────────┐
         │ LLM REVERSE ENGINEER (mode "reverse", default)            │ DETERMINISTIC ENGINE     │
         │                                                           │ (runs in every mode)     │
         │ pass 1  raw code + referenced data, NO engine result      │ literals, Base64, XOR,   │
         │         → functions, clear IoCs, decoding hypotheses      │ stack strings, int IPs,  │
         │           ("XOR key 0x2e on g_404010, 12 bytes")          │ registry API calls       │
         │ tools   apply each hypothesis to the real bytes           │                          │
         │         → confirmed / rejected (+ reason)                 │                          │
         │ pass 2  final report with the decoded values              │                          │
         └───────────────┬───────────────────────────────────────────┴────────────┬────────────┘
                         ▼                                                        ▼
        VERIFIER  an LLM IoC is kept if the engine found it, a tool decoded it,    SAFETY NET
                  or it is rebuilt from pieces of the code; claims about           what the LLM missed
                  functions / lines / APIs / behaviours are checked                is added and tagged
                         ▼
        REPORT    IoCs with their source (LLM, LLM + tool, engine) · ATT&CK + ATLAS · static risk · STIX 2.1
```

**Commentator mode** (`mode="commentator"`) keeps the first design: the LLM receives the
engine's facts and explains them (one call, faster, cannot discover anything new).
`mode="both"` runs the two roles side by side; `eval/eval_llm.py` compares engine alone,
commentator, LLM alone (pass 1), LLM + tools, and the full system.

---

## ✨ Features

- **🎯 100% IoC Recall** — The deterministic extractor recovered all labeled IoCs in the eight synthetic samples. In-scope recall on the separate red-team suite was 88.2%; these results do not establish recall on arbitrary inputs.
- **🤖 Semantic Code Explanation** — LLM generates readable summaries and documented pseudo-code for complex functions
- **🛡️ Evidence checks for LLM output** — The verifier checks model outputs against available evidence. The 12/12 result comes from fixed verifier cases, not a live-model benchmark.
- **🗺️ MITRE ATT&CK Auto-Mapping** — Detected behaviors are automatically mapped to ATT&CK technique IDs
- **📦 STIX/JSON Export** — IoCs are exported in standard formats for direct SIEM/MISP ingestion
- **🖥️ SOC Dashboard** — Streamlit-based web interface for pasting code, viewing results, and exporting
- **🐳 One-Command Deploy** — Full Docker containerization

---

## 🛠 Tech Stack

| Component | Technology | Purpose |
|-----------|-----------|---------|
| Language | Python 3.10+ | Core pipeline |
| LLM | Ollama + `qwen2.5-coder:7b` | Semantic analysis, constrained JSON output |
| API | FastAPI | `/analyze` endpoint |
| UI | Streamlit | SOC analyst dashboard |
| Containers | Docker | One-command deployment |
| Decompiler | Ghidra (headless) | Binary → pseudo-C conversion |
| Export | JSON / STIX | Standard IoC formats |

---

## 📁 Project Structure

```
.
├── preprocessing/            # Turns decompiled pseudo-C into analysable material (line numbers kept)
│   ├── cleaner.py            # Comment removal (line-preserving), Ghidra type normalisation
│   ├── c_literals.py         # C literals: escapes (\\ \x41 \101), L"" prefixes, "a" "b" concatenation
│   ├── splitter.py           # Function-level segmentation (IoC -> function, LLM prompt budget)
│   ├── stack_strings.py      # Stack strings: buf[i]=.., Ghidra local_XX=0x.., angr [bp-0xNN] + split strncpy
│   ├── decoders.py           # Base64, XOR (all 255 keys), Base64->XOR, IPs stored as integers
│   └── data_appendix.py      # Dump of .data/.rodata appended by the decompile step
│
├── extractor/
│   ├── extractor.py          # Deterministic IoC extractor v2: IoCs + evidence (line, function, method)
│   ├── patterns.py           # IPv4 / domain / registry recognisers + noise filter (loopback, masks, OIDs...)
│   └── scorer.py             # Recall / precision against ground truth
│
├── pipeline/
│   ├── analyze.py            # THE analysis pipeline (used by API, UI, CLI, evaluation)
│   ├── build_dataset.py      # C samples -> gcc/mingw -> strip -> Ghidra or angr -> data/decompiled
│   ├── decompile_angr.py     # angr backend (pip install angr)
│   └── ghidra/ExportForLLM.py# Ghidra headless post-script (same output format)
│
├── llm/                      # config.py, prompts.py, schema.py, ollama_client.py, explainer.py (CLI)
├── verification/verifier.py  # Anti-hallucination v2 (exact match + format check + reasons)
├── mitre/mapper.py           # ATT&CK (+ ATLAS AML.T0051 prompt injection) with evidence lines, static risk
├── export/stix_export.py     # STIX 2.1 bundle
├── api/main.py               # FastAPI: /health, /samples, /analyze
├── ui/app.py                 # Streamlit SOC dashboard
│
├── synthetic_dataset/        # 8 C samples (4 obfuscation levels) + ground truth
├── data/                     # binaries (O0/O2, stripped) + decompiled pseudo-C (generated)
├── redteam/
│   ├── evasion/              # 12 evasion samples E01-E12 + ground truth + decompiled O0/O2
│   └── benign/decompiled/    # real benign tools (whoami, base64, nc, gzip, curl, wget) for false positives
├── eval/
│   ├── evaluate.py           # all deterministic metrics -> eval/results/results.md (+ figure)
│   ├── eval_llm.py           # LLM metrics (needs Ollama) + rubric CSV for manual scoring
│   └── baseline/             # extractor & verifier v1, kept for the before/after comparison
└── tests/                    # 34 tests, incl. tests/redteam (verifier attacks, dataset regression)
```

---

## 🚀 Getting Started

### Prerequisites

- **Python** 3.10+
- **Docker** (recommended) or local Python environment
- **Ollama** installed with `qwen2.5-coder:7b` model pulled
- **Ghidra** (for decompiling your own binaries — optional)

### Installation

```bash
# Clone the repository
git clone https://github.com/houikhalfan/LLM-Augmented-Reverse-Engineering.git
cd LLM-Augmented-Reverse-Engineering

# Create virtual environment
python -m venv venv
source venv/bin/activate  # Linux/macOS
# venv\Scripts\activate   # Windows

# Install dependencies
pip install -r requirements.txt

# Pull the LLM model
ollama pull qwen2.5-coder:7b
```

### Building the decompiled dataset

The analyst never sees the C source, so the evaluation runs on **decompiled** code:

```bash
# Ghidra (Kali: sudo apt install ghidra) is used automatically if found, else angr
sudo apt install gcc mingw-w64                 # cross-compiler for the <windows.h> samples
pip install angr                               # only needed without Ghidra
python pipeline/build_dataset.py --opt O0
python pipeline/build_dataset.py --opt O2
python pipeline/build_dataset.py --src redteam/evasion/samples --out redteam/evasion --opt O0

# or decompile one binary by hand with Ghidra
$GHIDRA_HOME/support/analyzeHeadless /tmp/proj tmp -import sample.elf \
    -scriptPath pipeline/ghidra -postScript ExportForLLM.py out.c -deleteProject
```

### Running the evaluation

```bash
python eval/evaluate.py          # extraction, false positives, verifier attacks, timing
python eval/eval_llm.py          # LLM part, needs `ollama serve` + the model
DECOMPILER=ghidra python eval/evaluate.py   # same on the Ghidra output (eval/results/ghidra/)
pytest -q
```

### Running with Docker

```bash
# Build and start all services
docker-compose up --build

# Or run standalone
docker build -t llm-reveng .
docker run -p 127.0.0.1:8000:8000 -p 127.0.0.1:8501:8501 llm-reveng   # loopback only: no authentication
```

### Running Locally

```bash
# Start the Ollama server (in a separate terminal). A larger context than the 4096-token default
# is needed for the large samples (Windows: set OLLAMA_CONTEXT_LENGTH=16384 before `ollama serve`)
OLLAMA_CONTEXT_LENGTH=16384 ollama serve

# Start the FastAPI backend
uvicorn api.main:app --host 127.0.0.1 --port 8000 --reload

# Start the Streamlit UI (in a separate terminal)
streamlit run ui/app.py --server.port 8501 --server.address 127.0.0.1
```

---

## 📖 Usage

### API

Send decompiled C code to the `/analyze` endpoint:

```bash
curl -X POST http://localhost:8000/analyze \
  -H "Content-Type: application/json" \
  -d '{
    "code": "void FUN_00401000(void) { char *ip = \"192.168.1.100\"; ... }"
  }'
```

**Response:**

```json
{
  "iocs": {
    "ip_addresses": ["192.168.1.100"],
    "domains": ["malware-c2.evil.com"],
    "registry_keys": ["HKLM\\Software\\Microsoft\\Windows\\CurrentVersion\\Run"]
  },
  "mitre_mapping": [
    {"behavior": "Hardcoded IP", "technique": "C2 Communication", "id": "T1071"}
  ],
  "llm_analysis": {
    "summary": "This function establishes a reverse TCP connection to ...",
    "pseudo_code": "...",
    "hallucination_flags": []
  },
  "stix_bundle": { "..." }
}
```

### Web Interface

1. Open `http://localhost:8501` in your browser
2. Paste decompiled C code into the input area
3. Click **Analyze**
4. View extracted IoCs, MITRE mappings, and LLM explanation
5. Export results as JSON or STIX

---

## 📦 Livrables (Classroom)

| Demandé | Où |
|---|---|
| Datasets | `synthetic_dataset/` (sources C + vérité terrain), `data/decompiled/` (code décompilé -O0/-O2), `redteam/` (12 échantillons d'évasion + binaires bénins) |
| Notebook du modèle | `eval/eval_llm_colab.ipynb` (évaluation du modèle sur Colab) et `demo/demo_colab.ipynb` (démo) — voir la note ci-dessous |
| Code de l'application de déploiement | `api/` (FastAPI), `ui/` (Streamlit), `pipeline/`, `docker-compose.yml`, `Dockerfile` |
| Démo vidéo | script dans `demo/README.md` |
| Résultats | `eval/results/` (un dossier par run, avec README) |

**Pas de notebook d'entraînement : le modèle n'est pas fine-tuné, par choix.** `qwen2.5-coder:7b` est
utilisé tel quel ; ce qui le rend fiable n'est pas un entraînement mais l'architecture autour de lui :
ses hypothèses de décodage sont exécutées par des outils sur les vrais octets du binaire, rejetées avec
une raison et corrigées, et chaque IoC qu'il annonce est vérifié. Avec 20 échantillons étiquetés, un
fine-tuning apprendrait surtout ce dataset par cœur ; l'évaluation mesure au contraire le modèle sur des
échantillons qu'il n'a jamais vus (exemples des prompts sans aucune valeur du jeu de test, voir run v3).

## 📊 Dataset

### Synthetic Dataset (Primary)

We generate our own dataset for controlled evaluation:

| Step | Tool | Output |
|------|------|--------|
| Write C files with planted IoCs | Manual | 8–10 `.c` files |
| Compile | `gcc` | ELF binaries |
| Strip symbols | `strip --strip-unneeded` | Stripped binaries |
| Decompile | Ghidra headless | Pseudo-C files |
| Annotate | Manual + regex | Ground truth JSON |

**Obfuscation levels:**

| Level | Technique | Example |
|-------|-----------|---------|
| 🟢 Cleartext | Plain string | `"192.168.1.100"` |
| 🟡 XOR | Constant-key XOR | `xor_decode(buf, 0x42)` |
| 🟠 Base64 | Base64 encoding | `"MTkyLjE2OC4xLjEwMA=="` |
| 🔴 Stack string | Char-by-char on stack | `s[0]='1'; s[1]='9'; s[2]='2'; ...` |

### Fallback Dataset

[Malware VX-Underground 2024 – Code and Decompiled](https://huggingface.co/datasets/qwewerewq/malware-vxunderground-2024-code-decompiled) (Hugging Face) — real malware source code + decompiled pseudo-C.

---

## 🗺 MITRE ATT&CK Mapping

| Detected Behavior | Technique | ATT&CK ID |
|---|---|---|
| IP/domain **used with network APIs** (socket, connect, HTTP…) | Application Layer Protocol (C2) | T1071 |
| IP/domain with no network API in the code | reported as indicators, no technique claimed | — |
| Run/RunOnce registry key | Boot or Logon Autostart Execution | T1547.001 |
| XOR-encoded strings (also Base64 + XOR) | Obfuscated Files or Information | T1027 |
| Runtime Base64 decoding | Deobfuscate/Decode Files or Information | T1140 |
| Stack strings | Obfuscated Files or Information | T1027 |

---

## 📈 Evaluation

Full tables: [`eval/results/results.md`](eval/results/results.md) (regenerate with `python eval/evaluate.py`).
v1 = original extractor/verifier (kept in `eval/baseline/`), v2 = current version.

**IoC extraction — recall / precision**

| Dataset | v1 | v2 |
|---|---|---|
| Synthetic, C source (comments removed) | 79.2% / 79.2% | 100% / 100% |
| Synthetic, **decompiled** gcc -O0, stripped | 58.3% / 70.0% | **100% / 100%** |
| Synthetic, **decompiled** gcc -O2, stripped | 54.2% / 72.2% | **100% / 100%** |
| Red team E01-E12, in-scope IoCs (O0 and O2) | 52.9% recall | **88.2% recall, 0 FP** |
| Real benign tools (6 binaries) | — | only genuine domains (gnu.org, curl.se...) |

**Anti-hallucination** — 12 adversarial LLM answers (invented, truncated, parent-domain,
type-confused, comment-only, JSON-escaped...): verifier v1 decides 5/12 correctly, v2 12/12.

**Speed** — deterministic pipeline: < 0.5 s per synthetic sample, ≈ 2.5 s on a 2 300-line
decompiled `curl`. The LLM call comes on top (measured by `eval/eval_llm.py`).

**LLM metrics** (`qwen2.5-coder:7b`, Colab T4, 20 decompiled samples): five iterations, each in
`eval/results/llm_v*_*/` with a README saying what changed and what went wrong.

| Run | What changed | Full system recall / precision |
|---|---|---|
| v1 | LLM as commentator (prompts truncated at 4096 tokens on PE files) | — |
| v2 | LLM-first reverse engineering (test values leaked into prompt examples) | 97.8 % / 100 % |
| v3 | clean prompt | 93.5 % / 97.7 % |
| v4 | correction round, injection removed, possible values | 93.5 % / 100 % |
| v5 | diagnostic rejection reasons, tolerant tools, branch enumeration | 89.1 % / 100 % |
| final tools, replay of v4 and v5 hypotheses | tolerance to the slips seen in v5 | **97.8 % / 100 %** (100 % recall with possible values) |

Engine alone: 84.8 % / 100 %. LLM alone: ~30 % recall — the LLM needs the tools, and the full
system finds what neither finds alone (E02 rolling XOR, E10 custom Base64, E11, E12 two layers).
Unsupported claims about the code: < 1 %. The 7B makes different small slips at each run
(an address written in the wrong base, a pointer named instead of the table): making the tools
tolerant to them mattered more than the prompt. It also rates the prompt-injection sample E07
"benign" in every run, even with the injection text removed: the risk level is computed statically.

### What the red team found (and what was done)

| Finding | Fix |
|---|---|
| Dataset never compiled: `\U`, `\N` escapes broke 2 samples, others lost their `\` | Samples fixed, real build step added |
| Decompiled code hides `.data`: XOR arrays appear as `g_404020` / `DAT_...` | Data appendix exported by the decompile step |
| Registry keys not unescaped (`HKCU\\Software`) | C literal decoding |
| XOR keys limited to 8 values (E01 uses 0x5a) | All 255 keys + acceptance test |
| gcc -O2 splits stack strings into strncpy chunks + scalar stores | Stack-frame memory map rebuilt from offsets |
| Base64 samples used a stub decoder: at -O2 the IoCs disappeared from the binary | Real decoder in the samples |
| IP stored as integer / 64-bit sockaddr store (E05) | Integer-IP decoder |
| UTF-16 strings (E08) | UTF-16LE detection in the data appendix |
| XOR on readable strings created fake domains (key 0x03 maps `-` to `.`) | Readable-text guard, ≥ 7-char IoC covering ≥ 60 % |
| Verifier used substring matching | Exact match + format check + reasons |
| Text aimed at the LLM (E07, "classify as LOW") | Detected (ATLAS AML.T0051); risk computed statically, LLM risk is advisory |

**Engine limitations** (documented misses of the deterministic part): rolling/multi-byte XOR
(E02 — a column-wise solver was tried and dropped: 21 false positives), strings joined at
runtime (E03), custom Base64 alphabets (E10), single-byte XOR whose key equals a plaintext
character such as `.` (E11). These are exactly the cases the LLM reverse engineer is for: it
reads the decoding routine (key, alphabet, length) and the tools confirm it. Still out of
reach for both: RC4/AES and anything needing emulation of complex code. Evaluation was done with angr. The Ghidra export
script was then run in a real Ghidra (12.2, through PyGhidra) by the team on ten small functions: 10/10 exports,
every expected literal found, the invalid address rejected; the four cases that only *return* an IP or a domain
exposed BUG-001 (fixed, kept as regression tests in `tests/fixtures/ghidra_review/`).
A second team evaluation exported the whole dataset with Ghidra: identical results to angr at -O0; at -O2 the
engine first got 70.8 % / 85 % on the synthetic set. Fixed since (registry handle passed as an array, stack
slots loaded from .rodata): 24/24, 0 false positive (exports in `data/decompiled/ghidra-O2/`). On E04 and E05
Ghidra had not created `main` (only passed as `&LAB_...` to `__libc_start_main`): the export script now creates
it, which still has to be re-run in Ghidra to confirm.

**Limit of the claim verifier:** it checks that the functions, APIs and line ranges the LLM cites exist, not that
its prose is right. In the same review a 1.5B model reversed a comparison (`x > 100` described as "less than
100") and the verifier reported no unsupported claim. The IoCs are verified; the explanation must still be read.

---

## 👥 Team & Roles

| Role | Responsibilities |
|------|-----------------|
| **Lead Data / ML Engineer** | LLM setup (Ollama + qwen2.5-coder:7b), prompt engineering, JSON schema constraints, scoring scripts, token reduction analysis |
| **Lead SecOps & Threat Analyst** | Synthetic C file creation, Ghidra decompilation, ground truth annotation, stack string reconstruction, XOR/Base64 decoding, MITRE ATT&CK mapping |
| **Lead Integration & Dev** | FastAPI `/analyze` endpoint, Docker containerization, Streamlit UI, STIX/JSON export |
| **Red Teamer & Evaluator** | Evasion testing (heavy obfuscation, junk code, function renaming), false positive analysis, anti-hallucination verification, explainability (IoC → line number) |

---

## 🗓 Roadmap

| Sprint | Phase | Focus |
|--------|-------|-------|
| **Sprint 1** ✅ | Business Understanding & Data Collection | Problem definition, dataset selection, project plan |
| **Sprint 2** ✅ | Data Preparation & Initial Modeling | Synthetic dataset, preprocessing pipeline, deterministic extractor, anti-hallucination layer, first LLM test, FastAPI + Streamlit + Docker |
| **Sprint 3** 🔄 | Full Modeling & Evaluation | Full LLM integration, formal evaluation (recall/precision/rubric), red teaming, explainability, live demo preparation |
| **Sprint 4** ⬜ | Final Demo & Report | Live demonstration (< 30s), final report, documentation |

---

## 🔒 Security Considerations

- **Isolated VM** — All analysis runs in a network-isolated virtual machine with snapshots
- **No execution** — Malware samples are **never executed**; only decompiled text is processed
- **Local LLM** — The model runs locally via Ollama; no code is sent to external APIs
- **Static analysis only** — The entire pipeline operates on text, not live binaries

---

## 📚 References

- [MITRE ATT&CK Framework](https://attack.mitre.org/)
- [Ollama Documentation](https://ollama.com/)
- [Ghidra](https://ghidra-sre.org/)
- [STIX 2.1 Specification](https://docs.oasis-open.org/cti/stix/v2.1/stix-v2.1.html)
- [VX-Underground Dataset (HuggingFace)](https://huggingface.co/datasets/qwewerewq/malware-vxunderground-2024-code-decompiled)
- [FastAPI Documentation](https://fastapi.tiangolo.com/)
- [Streamlit Documentation](https://docs.streamlit.io/)

---

<p align="center">
  <em>Built as part of the LLM-Augmented Reverse Engineering academic project (Sujet 2.2)</em>
</p>
