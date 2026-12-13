"""
ui/app.py — Streamlit SOC Analyst Dashboard
LLM-Augmented Reverse Engineering

The dashboard calls the same pipeline as the API (pipeline/analyze.py):
it does not re-implement any analysis step.
"""

import json
import sys
from pathlib import Path

import streamlit as st

PROJECT_ROOT = Path(__file__).resolve().parent.parent
if str(PROJECT_ROOT) not in sys.path:
    sys.path.insert(0, str(PROJECT_ROOT))

from llm import config, ollama_client   # noqa: E402
from pipeline.analyze import analyze    # noqa: E402

st.set_page_config(page_title="LLM Reverse Engineering | SOC Dashboard", page_icon="🔬",
                   layout="wide", initial_sidebar_state="expanded")

# Custom Cyber Threat Intel CSS Styling
st.markdown("""
<style>
    .metric-card {
        background-color: #1e222d;
        border-radius: 8px;
        padding: 15px;
        border-left: 4px solid #00c0f0;
        margin-bottom: 10px;
    }
    .badge-critical {
        background-color: #d9534f;
        color: white;
        padding: 4px 8px;
        border-radius: 4px;
        font-weight: bold;
    }
    .badge-high {
        background-color: #f0ad4e;
        color: white;
        padding: 4px 8px;
        border-radius: 4px;
        font-weight: bold;
    }
    .badge-medium {
        background-color: #0275d8;
        color: white;
        padding: 4px 8px;
        border-radius: 4px;
        font-weight: bold;
    }
    .badge-low {
        background-color: #5cb85c;
        color: white;
        padding: 4px 8px;
        border-radius: 4px;
        font-weight: bold;
    }
    .ioc-pill {
        display: inline-block;
        background-color: #2b313e;
        border: 1px solid #414a5c;
        color: #00d2ff;
        padding: 3px 10px;
        margin: 3px;
        border-radius: 12px;
        font-family: monospace;
        font-size: 0.9em;
    }
    .mitre-pill {
        display: inline-block;
        background-color: #1b382b;
        border: 1px solid #28a745;
        color: #85e89d;
        padding: 4px 10px;
        margin: 4px;
        border-radius: 6px;
        font-size: 0.85em;
    }
</style>
""", unsafe_allow_html=True)

# ─────────────────────────────────────────────────────────────────────────────
# Sidebar
# ─────────────────────────────────────────────────────────────────────────────
st.sidebar.title("🔬 Controls & Dataset")
ollama_online = ollama_client.is_alive()
if ollama_online:
    st.sidebar.success("🟢 Ollama: online")
else:
    st.sidebar.warning("🟡 Ollama: offline — deterministic analysis only")
selected_model = st.sidebar.text_input("Ollama model", value=config.DEFAULT_MODEL)
use_llm = st.sidebar.checkbox("Use the LLM", value=ollama_online)

st.sidebar.markdown("---")
st.sidebar.subheader("📁 Load a sample")
SOURCES = {
    "Decompiled (what the analyst gets)": PROJECT_ROOT / "data" / "decompiled",
    "Red-team evasion set (decompiled)": PROJECT_ROOT / "redteam" / "evasion" / "decompiled",
    "C source (reference only)": PROJECT_ROOT / "synthetic_dataset" / "samples",
}
source = st.sidebar.radio("Dataset", list(SOURCES))
base = SOURCES[source]
files = sorted(base.rglob("*.c")) if base.exists() else []
names = ["-- Manual input --"] + [str(f.relative_to(base)) for f in files]
choice = st.sidebar.selectbox("Sample", names, index=1 if len(names) > 1 else 0)
if source.startswith("C source"):
    st.sidebar.caption("⚠️ Sources contain comments and symbols a real binary does not have: "
                       "evaluate on decompiled code.")

if choice != "-- Manual input --":
    default_code = (base / choice).read_text(encoding="utf-8", errors="ignore")
    sample_label = Path(choice).name
else:
    sample_label = "manual_input.c"
    default_code = """void FUN_00401000(void)
{
  undefined4 local_28; undefined4 local_24; undefined4 local_20; undefined4 local_1c;
  local_28 = 0x2e333032;
  local_24 = 0x31312e30;
  local_20 = 0x39392e33;
  local_1c = 0;
  RegOpenKeyExA((HKEY)0xffffffff80000001,"Software\\Microsoft\\Windows\\CurrentVersion\\Run",0,2,&local_10);
  RegSetValueExA(local_10,"Updater",0,1,"C:\\Users\\Public\\upd.exe",0x1a);
  connect_to(&local_28, 0x115c);
}"""

# ─────────────────────────────────────────────────────────────────────────────
# Main view
# ─────────────────────────────────────────────────────────────────────────────
st.title("🔬 LLM-Augmented Reverse Engineering")
st.caption("Deterministic IoC extraction with evidence • LLM explanation • Anti-hallucination • ATT&CK • STIX 2.1")
code_input = st.text_area("Decompiled pseudo-C (Ghidra / angr, with data appendix):", value=default_code, height=220)
if st.button("🚀 Analyze", type="primary"):
    with st.spinner("Running the pipeline..."):
        st.session_state["result"] = analyze(code_input, model=selected_model, use_llm=use_llm,
                                             sample_name=sample_label)

if "result" in st.session_state:
    r = st.session_state["result"]
    simple, ex, meta, v = r["iocs_simple"], r["explanation"], r["llm"], r["verification"]
    st.markdown("---")
    m1, m2, m3, m4, m5 = st.columns(5)
    m1.metric("🎯 IoCs", sum(len(x) for x in simple.values()))
    m2.metric("🛡️ Risk (static)", r["risk"]["final"],
              delta=f"LLM: {r['risk']['llm']}" if meta["used"] else None, delta_color="off")
    m3.metric("🚫 Hallucinations blocked", v["total_hallucinated"] if v else 0)
    m4.metric("🗺️ Techniques", len(r["mitre"]))
    m5.metric("⏱️ Time", f"{r['timing']['total_s']} s")
    for f in r["risk"]["flags"]:
        st.warning("⚠️ " + f)

    t_ioc, t_ev, t_llm, t_ver, t_mitre, t_exp = st.tabs([
        "🎯 IoCs", "🔎 Evidence & decoded strings", "🤖 LLM explanation",
        "🛡️ Anti-hallucination audit", "🗺️ MITRE ATT&CK", "📦 Export"])

    with t_ioc:
        cols = st.columns(3)
        for col, (key, title, icon) in zip(cols, [("ips", "IP addresses", "📡"), ("domains", "Domains", "🌍"),
                                                   ("registry_keys", "Registry keys", "🔑")]):
            with col:
                st.markdown(f"#### {title}")
                if not r["iocs"][key]:
                    st.info("None")
                for i in r["iocs"][key]:
                    lines = ", ".join(str(e["line"]) for e in i["evidence"])
                    methods = ", ".join(sorted({e["method"] for e in i["evidence"]}))
                    st.markdown(f"<span class='ioc-pill'>{icon} {i['value']}</span>", unsafe_allow_html=True)
                    st.caption(f"line(s) {lines} · {methods}")

    with t_ev:
        st.subheader("Where each IoC comes from")
        rows = [{"type": t, "value": i["value"], "line": e["line"], "function": e["function"],
                 "method": e["method"], "detail": e["detail"]}
                for t in r["iocs"] for i in r["iocs"][t] for e in i["evidence"]]
        st.dataframe(rows, use_container_width=True)
        st.subheader("Strings recovered by decoding (not readable in the code as-is)")
        st.dataframe(r["decoded_strings"], use_container_width=True)
        if r["discarded_candidates"]:
            st.subheader("Discarded candidates (false-positive filter)")
            st.dataframe(r["discarded_candidates"], use_container_width=True)

    with t_llm:
        st.markdown(f"**Engine:** `{meta['model'] if meta['used'] else 'none — ' + (meta['error'] or 'LLM disabled')}`")
        if meta["used"]:
            st.caption(f"{meta['metrics'].get('wall_s')} s · prompt {meta['metrics'].get('prompt_tokens')} tok · "
                       f"output {meta['metrics'].get('output_tokens')} tok · {meta['functions_omitted']} function(s) "
                       f"left out of the prompt")
        st.markdown("##### Summary")
        st.write(ex["summary"])
        if ex["attack_logic"]:
            st.markdown("##### Attack logic")
            st.write(ex["attack_logic"])
        if ex["functions"]:
            st.markdown("##### Functions")
            st.dataframe(ex["functions"], use_container_width=True)
        if ex["suspicious_apis"]:
            st.markdown("##### Suspicious APIs")
            st.markdown(" ".join(f"`{a}`" for a in ex["suspicious_apis"]))
        if ex["pseudo_code"]:
            st.markdown("##### Cleaned pseudo-code")
            st.code(ex["pseudo_code"], language="c")
        if ex["notes"]:
            st.info(ex["notes"])
        if meta["schema_issues"]:
            st.caption("Schema corrections: " + "; ".join(meta["schema_issues"]))

    with t_ver:
        if v is None:
            st.info("No LLM output to verify.")
        else:
            if not v["rejections"]:
                st.success("✅ Every IoC claimed by the LLM is an extracted IoC.")
            for rej in v["rejections"]:
                st.error(f"❌ {rej['type']}: `{rej['value']}` — {rej['reason']}")
            for t, vals in v["unverifiable"].items():
                for val in vals:
                    st.warning(f"🔍 needs review ({t}): `{val}`")
            st.markdown("##### Confirmed by the extractor")
            st.json(v["verified"])
            st.markdown("##### Extracted but not mentioned by the LLM")
            st.json(v["missed_by_llm"])

    with t_mitre:
        if not r["mitre"]:
            st.info("No technique matched.")
        for m in r["mitre"]:
            with st.expander(f"🏷️ {m['id']} — {m['technique']}", expanded=True):
                st.markdown(f"**Behaviour:** {m['behavior']}")
                st.markdown(f"**Evidence lines:** {', '.join(map(str, m['evidence_lines'])) or '—'}")
                st.markdown(f"[🔗 Reference]({m['url']})")

    with t_exp:
        e1, e2 = st.columns(2)
        report = {k: val for k, val in r.items() if k != "stix_bundle"}
        with e1:
            st.download_button("⬇️ JSON report", json.dumps(report, indent=2, ensure_ascii=False),
                               file_name=f"{r['sample_name']}_report.json", mime="application/json",
                               use_container_width=True)
        with e2:
            st.download_button("⬇️ STIX 2.1 bundle", json.dumps(r["stix_bundle"], indent=2),
                               file_name=f"{r['sample_name']}_stix2.json", mime="application/json",
                               use_container_width=True)
        st.code(json.dumps(r["stix_bundle"], indent=2)[:1500] + "\n...", language="json")
