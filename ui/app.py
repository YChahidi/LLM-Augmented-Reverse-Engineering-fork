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
MODE_LABELS = {"Reverse engineer — the LLM reverses the code (2 passes + tools)": "reverse",
               "Commentator — the LLM explains the engine's findings (1 call)": "commentator",
               "Both (comparison)": "both"}
mode = MODE_LABELS[st.sidebar.radio("LLM role", list(MODE_LABELS))]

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
    if not code_input.strip():                     # same rule as the API (HTTP 400 on an empty payload)
        st.session_state.pop("result", None)
        st.warning("Paste decompiled code or pick a sample first.")
        st.stop()
    with st.spinner("Running the pipeline..."):
        st.session_state["result"] = analyze(code_input, model=selected_model, use_llm=use_llm,
                                             sample_name=sample_label, mode=mode)

if "result" in st.session_state:
    r = st.session_state["result"]
    simple, ex, meta, v, rev, com = (r["iocs_simple"], r["explanation"], r["llm"], r["verification"],
                                     r["reverse"], r["commentator"])
    st.markdown("---")
    m1, m2, m3, m4, m5 = st.columns(5)
    m1.metric("🎯 IoCs", sum(len(x) for x in simple.values()))
    llm_new = sum(1 for t in r["iocs_final"] for e in r["iocs_final"][t] if "engine" not in e["sources"])
    m2.metric("🧠 Found by the LLM only", llm_new)
    m3.metric("🚫 Hallucinations blocked", (v["total_hallucinated"] if v else 0) +
              (r["claims"]["n_unsupported"] if r["claims"] else 0))
    m4.metric("🛡️ Risk (static)", r["risk"]["final"],
              delta=f"LLM: {r['risk']['llm']}" if meta["used"] else None, delta_color="off")
    m5.metric("⏱️ Time", f"{r['timing']['total_s']} s")
    if meta["error"]:
        st.caption("LLM: " + meta["error"])
    for f in r["risk"]["flags"]:
        st.warning("⚠️ " + f)

    t_ioc, t_rev, t_llm, t_ver, t_ev, t_mitre, t_exp = st.tabs([
        "🎯 IoCs", "🧠 LLM reverse engineering", "📝 Explanation", "🛡️ Verification",
        "🔎 Engine evidence", "🗺️ MITRE ATT&CK", "📦 Export"])

    SRC = {"engine": "🔧 engine", "llm": "🧠 LLM", "llm+tool": "🧠 LLM + 🔧 tool",
           "llm, rebuilt from pieces": "🧠 LLM (rebuilt from pieces)", "missed by the LLM": "⚠️ missed by the LLM"}
    with t_ioc:
        cols = st.columns(3)
        for col, (key, title, icon) in zip(cols, [("ips", "IP addresses", "📡"), ("domains", "Domains", "🌍"),
                                                   ("registry_keys", "Registry keys", "🔑")]):
            with col:
                st.markdown(f"#### {title}")
                if not r["iocs_final"][key]:
                    st.info("None")
                for e in r["iocs_final"][key]:
                    st.markdown(f"<span class='ioc-pill'>{icon} {e['value']}</span>", unsafe_allow_html=True)
                    lines = ", ".join(str(x["line"]) for x in e["evidence"])
                    st.caption(" · ".join(SRC.get(s_, s_) for s_ in e["sources"]) + (f" · line(s) {lines}" if lines else ""))

        if r.get("iocs_possible") and any(r["iocs_possible"].values()):
            st.markdown("#### ❔ Possible values (depend on the execution path — not exported)")
            for t, vals in r["iocs_possible"].items():
                for val in vals:
                    st.warning(f"{t}: `{val}` — built from branch-dependent pieces of the code")

    with t_rev:
        if not rev or not rev.get("pass1"):
            st.info("Reverse mode not run (choose 'Reverse engineer' or 'Both' with the LLM on).")
        else:
            st.markdown("##### 1. What the LLM understood (pass 1, raw code only)")
            st.write(rev["pass1"]["summary"])
            st.markdown("##### 2. Its decoding hypotheses, tested by the tools on the real bytes"
                        " (🔁 = corrected after a rejection)")
            if rev.get("injection_removed"):
                st.info(f"🛡️ {rev['injection_removed']} piece(s) of text addressed to an AI were removed "
                        "from what the model saw.")
            for t in rev["tool_results"]:
                h = {k: x for k, x in t["hypothesis"].items() if x not in (None, "")}
                ok = t["status"] == "confirmed"
                box = st.success if ok else st.error
                ok = ok or t["status"] == "possible"
                box = st.success if t["status"] == "confirmed" else st.warning if t["status"] == "possible" else st.error
                box(f"{'🔁 ' if t.get('retry') else ''}{'✅' if t['status'] == 'confirmed' else '❔' if t['status'] == 'possible' else '❌'} {h.get('method')} on `{h.get('target')}`"
                    + (f" key `{h.get('key') or h.get('key_ref')}`" if h.get('key') or h.get('key_ref') else "")
                    + (f" → **{', '.join(t['decoded'])}**" if t["decoded"] else "") + f" — {t['reason']}")
                if h.get("reason"):
                    st.caption("LLM's reasoning: " + str(h["reason"]))
            if not rev["tool_results"]:
                st.caption("The LLM proposed no decoding.")
            st.markdown("##### 3. IoCs claimed")
            c1, c2 = st.columns(2)
            c1.markdown("**Pass 1 (alone)**")
            c1.json(rev["iocs_claimed"]["pass1"])
            c2.markdown("**Pass 2 (with tool results)**")
            c2.json(rev["iocs_claimed"]["final"])

    with t_llm:
        st.markdown(f"**Engine:** `{(meta['model'] + ' — ' + meta['mode']) if meta['used'] else 'none'}`")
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
            st.markdown("##### Documented pseudo-code")
            st.code(ex["pseudo_code"], language="c")
        if ex["notes"]:
            st.info(ex["notes"])
        if com and com.get("explanation") and rev and rev.get("explanation"):
            with st.expander("Commentator's explanation (for comparison)"):
                st.write(com["explanation"]["summary"])
                st.write(com["explanation"]["attack_logic"])
        if meta["schema_issues"]:
            st.caption("Schema corrections: " + "; ".join(meta["schema_issues"]))

    with t_ver:
        if v is None:
            st.info("No LLM output to verify.")
        else:
            st.markdown("##### IoCs claimed by the LLM")
            if not v["rejections"]:
                st.success("✅ Every IoC claimed by the LLM is backed by the engine, a tool or the code.")
            for rej in v["rejections"]:
                st.error(f"❌ {rej['type']}: `{rej['value']}` — {rej['reason']}")
            for t, vals in v["unverifiable"].items():
                for val in vals:
                    st.warning(f"🔍 needs review ({t}): `{val}`")
        if r["claims"]:
            c = r["claims"]
            st.markdown(f"##### Statements about the code — {c['n_unsupported']} unsupported out of {c['n_claims']}")
            st.dataframe(c["claims"], use_container_width=True)

    with t_ev:
        rows = [{"type": t, "value": i["value"], "line": e["line"], "function": e["function"],
                 "method": e["method"], "detail": e["detail"]}
                for t in r["iocs"] for i in r["iocs"][t] for e in i["evidence"]]
        st.subheader("Deterministic engine: where each IoC comes from")
        st.dataframe(rows, use_container_width=True)
        st.subheader("Strings the engine decoded")
        st.dataframe(r["decoded_strings"], use_container_width=True)
        if r["discarded_candidates"]:
            st.subheader("Discarded candidates (false-positive filter)")
            st.dataframe(r["discarded_candidates"], use_container_width=True)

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
