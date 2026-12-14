import sys
import types
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

from preprocessing.c_literals import find_literals, unescape
from preprocessing.cleaner import strip_comments
from preprocessing.data_appendix import render
from extractor.extractor import extract_from_code, extract_detailed


def test_unescape_and_concat():
    assert unescape(r"HKCU\\Software\\Run") == "HKCU\\Software\\Run"
    assert unescape(r"\x41\102C") == "ABC"
    texts = [t for t, _ in find_literals('x = "203.0." "113.7";')]
    assert "203.0.113.7" in texts


def test_comments_are_not_evidence():
    code = 'int f(void){ return 0; } /* decodes to: 203.0.113.88 */ // c2.ghost.test'
    assert "203.0.113.88" not in strip_comments(code)
    assert extract_from_code(code) == {"ips": [], "domains": [], "registry_keys": []}


def test_ghidra_multibyte_stack_string():
    code = """void FUN_00101169(void)
{
  undefined4 local_28; undefined4 local_24; undefined4 local_20; undefined4 local_1c;
  local_28 = 0x2e333032;
  local_24 = 0x31312e30;
  local_20 = 0x39392e33;
  local_1c = 0;
}"""
    d = extract_detailed(code)
    ip = d["iocs"]["ips"][0]
    assert ip["value"] == "203.0.113.99"
    assert ip["evidence"][0]["method"] == "stack" and ip["evidence"][0]["function"] == "FUN_00101169"


def test_angr_split_buffers_are_rejoined():
    code = """void sub_401190(void)
{
    char v0[8];  // [bp-0x88]
    char v1[4];  // [bp-0x80]
    unsigned short v2;  // [bp-0x7c]
    strncpy(v1, "00.7", 4);
    strncpy(v0, "198.51.1", 8);
    v2 = 55;
}"""
    assert extract_from_code(code)["ips"] == ["198.51.100.77"]


def test_sockaddr_64bit_store():
    code = "void f(void){ *(unsigned long *)&v0.sin_family = 5436127098635878402; }"
    assert extract_from_code(code)["ips"] == ["203.0.113.75"]


def test_registry_from_api_calls():
    code = ('void f(void){ RegOpenKeyExA(0xffffffff80000001, "Software\\\\Microsoft\\\\Windows\\\\'
            'CurrentVersion\\\\Run", 0, KEY_SET_VALUE, &v0);\n RegSetValueExA(v0, "SvcHost32", 0, 1, x, 4); }')
    assert extract_from_code(code)["registry_keys"] == [
        "HKCU\\Software\\Microsoft\\Windows\\CurrentVersion\\Run\\SvcHost32"]


def test_base64_then_xor():
    assert extract_from_code('char *e = "BQcEGQcZBgYEGQ8F";')["ips"] == ["203.0.113.82"]


def test_noise_is_discarded_with_reason():
    d = extract_detailed('char *a="127.0.0.1"; char *b="255.255.255.0"; char *c="v1.2.3.4"; char *d="install.sh";')
    assert all(not d["iocs"][t] for t in d["iocs"])
    reasons = {x["reason"] for x in d["discarded"]}
    assert {"loopback", "netmask", "version number", "probable filename"} <= reasons


def test_readable_text_is_not_xor_decoded():
    # key 0x03 maps '-' to '.': this option name must not become a "domain"
    assert extract_from_code('char *o = "happy-eyeballs-timeout-ms";')["domains"] == []


def test_ghidra_script_matches_python_appendix():
    """pipeline/ghidra/ExportForLLM.py re-implements the appendix in Jython: same output."""
    for name in ("ghidra", "ghidra.app", "ghidra.app.decompiler", "ghidra.util", "ghidra.util.task"):
        sys.modules.setdefault(name, types.ModuleType(name))
    sys.modules["ghidra.app.decompiler"].DecompInterface = object
    sys.modules["ghidra.util.task"].ConsoleTaskMonitor = object
    src = (ROOT / "pipeline" / "ghidra" / "ExportForLLM.py").read_text().replace("\nmain()\n", "\n")
    ns = {}
    exec(compile(src, "ExportForLLM.py", "exec"), ns)
    data = bytes([0x73, 0x7b, 0x7a, 0x00, 0x00]) + "wide".encode("utf-16-le") + b"\x00\x00" + \
        bytes([0x0a, 0x09, 0xff, 0x01, 0x00]) + b"hello world\x00"
    jy = ns["render_section"](".data", 0x404000, list(data))
    py = render([(".data", 0x404000, data)]).strip().split("\n")[2:]
    assert jy[1:] == py


def test_mitre_no_c2_claim_without_network_api():
    """BUG-001: an IP and a domain alone are not C2 communication (T1071 needs a network API)."""
    from mitre.mapper import map_mitre
    det = {"iocs": {"ips": [{"value": "203.0.113.9", "evidence": [{"line": 3, "method": "plain"}]}],
                    "domains": [{"value": "c2.example.test", "evidence": [{"line": 4, "method": "plain"}]}],
                    "registry_keys": []}}
    quiet = 'void f(void){\n  char *a = "203.0.113.9";\n  char *b = "c2.example.test";\n  printf("%s %s", a, b);\n}'
    assert "T1071" not in {t["id"] for t in map_mitre(quiet, detailed=det)}
    talking = quiet.replace('printf("%s %s", a, b);', 's = socket(2, 1, 0); connect(s, a, 16);')
    assert "T1071" in {t["id"] for t in map_mitre(talking, detailed=det)}


def test_dashboard_rejects_empty_input():
    """BUG-002: the dashboard refuses an empty submission, like the API."""
    from streamlit.testing.v1 import AppTest
    at = AppTest.from_file(str(ROOT / "ui" / "app.py"), default_timeout=60).run()
    at.text_area[0].set_value("   \n").run()
    at.button[0].click().run()
    assert not at.exception and "result" not in at.session_state
    assert any("Paste decompiled code" in w.value for w in at.warning)


def test_ghidra_script_creates_main_passed_to_libc_start_main():
    """Ghidra -O2 exports of E04/E05 had no main(): it is only passed as `&LAB_...` to
    __libc_start_main and Ghidra did not create a function there. Simulated Ghidra API."""
    for name in ("ghidra", "ghidra.app", "ghidra.app.decompiler", "ghidra.util", "ghidra.util.task"):
        sys.modules.setdefault(name, types.ModuleType(name))
    sys.modules["ghidra.app.decompiler"].DecompInterface = object
    sys.modules["ghidra.util.task"].ConsoleTaskMonitor = object
    src = (ROOT / "pipeline" / "ghidra" / "ExportForLLM.py").read_text().replace("\nmain()\n", "\n")
    functions, created = {0x1040: "entry"}, []

    class Res:
        def decompileCompleted(self): return True
        def getDecompiledFunction(self):
            return types.SimpleNamespace(getC=lambda: "__libc_start_main(&LAB_00101080,param_2,&param_3);")

    class Blk:
        def isExecute(self): return True

    ns = {
        "currentProgram": types.SimpleNamespace(
            getSymbolTable=lambda: types.SimpleNamespace(getExternalEntryPointIterator=lambda: [0x1040]),
            getMemory=lambda: types.SimpleNamespace(getBlock=lambda a: Blk())),
        "getFunctionAt": lambda a: functions.get(a),
        "toAddr": lambda v: v,
        "disassemble": lambda a: True,
        "createFunction": lambda a, name: (created.append(a), functions.setdefault(a, "main"))[1],
    }
    exec(compile(src, "ExportForLLM.py", "exec"), ns)
    ifc = types.SimpleNamespace(decompileFunction=lambda f, t, m: Res())
    assert ns["recover_entry_targets"](ifc, None) == 1 and created == [0x101080]
    assert ns["recover_entry_targets"](ifc, None) == 0          # already a function: nothing to do
