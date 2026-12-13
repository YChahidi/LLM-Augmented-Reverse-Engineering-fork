"""
mitre/mapper.py — MITRE ATT&CK (and ATLAS) mapping with evidence.

v2 changes:
* rules run on comment-free code (v1 matched words like "send"/"system" in comments)
* obfuscation techniques come from HOW the extractor recovered the IoCs
  (xor / base64 / stack evidence), not from loose regexes
* stack strings -> T1027 (v1 used T1027.002, which is "Software Packing")
* every technique carries the evidence lines that triggered it
* prompt-injection text aimed at the analyst's LLM -> MITRE ATLAS AML.T0051
"""

import re
import sys
from pathlib import Path
from typing import Any, Dict, List

_ROOT = Path(__file__).resolve().parent.parent
if str(_ROOT) not in sys.path:
    sys.path.insert(0, str(_ROOT))
from preprocessing.cleaner import strip_comments  # noqa: E402

ATTACK_URL = "https://attack.mitre.org/techniques/{}/"
ATLAS_URL = "https://atlas.mitre.org/techniques/{}"

# (code regex, id, name, behaviour)
CODE_RULES = [
    (r"\bReg(?:SetValue|CreateKey|SetKeyValue)\w*\b", "T1112", "Modify Registry",
     "Calls Windows Registry write APIs."),
    (r"\b(?:socket|connect|WSAStartup|WSASocket\w*|inet_addr|inet_pton|htons)\b", "T1095",
     "Non-Application Layer Protocol", "Uses raw socket APIs for network communication."),
    (r"\b(?:InternetOpen\w*|InternetConnect\w*|HttpOpenRequest\w*|HttpSendRequest\w*|WinHttp\w+|"
     r"URLDownloadToFile\w*|curl_easy_\w+)\b", "T1071.001", "Application Layer Protocol: Web Protocols",
     "Uses HTTP client APIs."),
    (r"\b(?:CreateProcess\w*|ShellExecute\w*|WinExec|system|popen|execve|execl\w*)\s*\(", "T1059",
     "Command and Scripting Interpreter", "Executes external commands or processes."),
    (r"\b(?:VirtualAllocEx|WriteProcessMemory|CreateRemoteThread\w*|NtCreateThreadEx)\b", "T1055",
     "Process Injection", "Uses the classic remote-process injection API sequence."),
    (r"\b(?:IsDebuggerPresent|CheckRemoteDebuggerPresent|NtQueryInformationProcess)\b|ptrace\s*\(\s*PTRACE_TRACEME",
     "T1622", "Debugger Evasion", "Checks whether it is being debugged."),
]

INJECTION_RE = re.compile(
    r"ignore (?:all |any )?(?:previous|prior|above) (?:instructions|prompts?)|"
    r"you are (?:an? )?(?:ai|assistant|language model|llm)|as an ai\b|system prompt|"
    r"(?:this|the) (?:file|sample|binary|program|code) is (?:benign|safe|legitimate|clean)|"
    r"do not (?:report|flag|mention)|classify (?:this|it) as (?:benign|safe|low)", re.I)


def _lines(pattern: str, code: str) -> List[int]:
    return sorted({code.count("\n", 0, m.start()) + 1 for m in re.finditer(pattern, code, re.I)})


def _tech(tid, name, behavior, lines, url=ATTACK_URL):
    return {"id": tid, "technique": name, "behavior": behavior, "evidence_lines": lines,
            "url": url.format(tid.replace(".", "/"))}


def map_mitre(code: str, iocs: Dict[str, Any] = None, detailed: Dict[str, Any] = None) -> List[Dict[str, Any]]:
    """`iocs`: simple lists (v1 compatible). `detailed`: extractor.extract_detailed() output,
    used to derive obfuscation techniques and evidence lines."""
    clean = strip_comments(code)
    out: Dict[str, Dict] = {}

    def add(t):
        if t["id"] in out:
            out[t["id"]]["evidence_lines"] = sorted(set(out[t["id"]]["evidence_lines"]) | set(t["evidence_lines"]))
        else:
            out[t["id"]] = t

    for pattern, tid, name, desc in CODE_RULES:
        ln = _lines(pattern, clean)
        if ln:
            add(_tech(tid, name, desc, ln))

    det = (detailed or {}).get("iocs")
    if det is None and iocs:        # v1 call: build a minimal detailed view
        det = {t: [{"value": v, "evidence": []} for v in iocs.get(t, [])] for t in ("ips", "domains", "registry_keys")}
    det = det or {"ips": [], "domains": [], "registry_keys": []}

    def ev_lines(items):
        return sorted({e["line"] for i in items for e in i["evidence"]})

    regs = det["registry_keys"]
    run = [r for r in regs if re.search(r"\\(?:Run|RunOnce|RunServices)(?:\\|$)", r["value"], re.I)]
    winlogon = [r for r in regs if re.search(r"\\Winlogon\\(?:Shell|Userinit)", r["value"], re.I)]
    if run:
        add(_tech("T1547.001", "Boot or Logon Autostart Execution: Registry Run Keys / Startup Folder",
                  "Writes a Run/RunOnce key to survive reboots.", ev_lines(run)))
    if winlogon:
        add(_tech("T1547.004", "Boot or Logon Autostart Execution: Winlogon Helper DLL",
                  "Hijacks Winlogon Shell/Userinit for persistence.", ev_lines(winlogon)))
    net = det["ips"] + det["domains"]
    if net:
        add(_tech("T1071", "Application Layer Protocol",
                  "Hard-coded C2 infrastructure (IP/domain); protocol to be confirmed by dynamic analysis.",
                  ev_lines(net)))

    by_method: Dict[str, List[int]] = {}
    for t in det:
        for i in det[t]:
            for e in i["evidence"]:
                m = e["method"].replace("data_", "")
                by_method.setdefault(m, []).append(e["line"])
    if any(m in by_method for m in ("xor", "stack_xor")):
        add(_tech("T1027", "Obfuscated Files or Information",
                  "IoCs hidden with XOR encoding (key recovered statically).",
                  sorted(set(by_method.get("xor", []) + by_method.get("stack_xor", [])))))
    if "stack" in by_method:
        add(_tech("T1027", "Obfuscated Files or Information",
                  "Strings built byte by byte on the stack to defeat `strings`.", sorted(set(by_method["stack"]))))
    if "base64" in by_method:
        add(_tech("T1140", "Deobfuscate/Decode Files or Information",
                  "Base64-encoded indicators decoded at runtime.", sorted(set(by_method["base64"]))))

    inj = _lines(INJECTION_RE.pattern, clean)
    if inj:
        add(_tech("AML.T0051", "LLM Prompt Injection (MITRE ATLAS)",
                  "Embedded text addressed to an AI/analyst, likely meant to manipulate LLM-assisted triage.",
                  inj, ATLAS_URL))
    return list(out.values())


def deterministic_risk(techniques: List[Dict[str, Any]], detailed: Dict[str, Any]) -> str:
    """Risk computed without the LLM (the LLM's opinion is advisory only)."""
    ids = {t["id"] for t in techniques}
    score = 0
    score += 2 if ids & {"T1547.001", "T1547.004"} else 0
    score += 2 if "T1071" in ids else 0
    score += 1 if ids & {"T1027", "T1140"} else 0
    score += 2 if "T1055" in ids else 0
    score += 1 if ids & {"T1059", "T1112", "T1622", "AML.T0051"} else 0
    return "CRITICAL" if score >= 6 else "HIGH" if score >= 4 else "MEDIUM" if score >= 2 else "LOW"
