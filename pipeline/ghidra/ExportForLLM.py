# Export every function as pseudo-C + a dump of the initialized data sections.
# Output format identical to pipeline/decompile_angr.py (see preprocessing/data_appendix.py).
#
# Usage (Ghidra headless, e.g. on Kali: sudo apt install ghidra):
#   $GHIDRA_HOME/support/analyzeHeadless /tmp/ghidra_proj tmp \
#       -import data/binaries/sample_05_xor.elf \
#       -scriptPath pipeline/ghidra -postScript ExportForLLM.py data/decompiled/sample_05_xor.c \
#       -deleteProject
#
# Written to run under both Jython 2.7 (Ghidra <= 11.2) and PyGhidra (Python 3):
# no f-strings, no Python-3-only syntax.
# @category LLM-RE

import re

from ghidra.app.decompiler import DecompInterface
from ghidra.util.task import ConsoleTaskMonitor

MARKER = "/* ==== DATA APPENDIX: initialized data sections (exported by the decompile step) ==== */"
DATA_SECTIONS = (".rodata", ".data", ".rdata")
MAX_ITEM = 4096


def c_escape(s):
    out = []
    for ch in s:
        o = ord(ch)
        if ch in '\\"':
            out.append("\\" + ch)
        elif 32 <= o < 127:
            out.append(ch)
        else:
            out.append("\\x%02x" % o)
    return "".join(out)


def utf16_run(data, i):
    j = i
    while j + 1 < len(data) and 32 <= data[j] < 127 and data[j + 1] == 0:
        j += 2
    if (j - i) // 2 >= 4:
        return j - i
    return 0


def render_section(name, base, data):
    lines = ["/* section %s @ 0x%x (%d bytes) */" % (name, base, len(data))]
    short = []
    i, n = 0, len(data)
    while i < n:
        if data[i] == 0:
            i += 1
            continue
        k = utf16_run(data, i)
        if k:
            txt = "".join(chr(data[x]) for x in range(i, i + k, 2))
            lines.append('static const wchar_t data_%x[] = L"%s";' % (base + i, c_escape(txt)))
            i += k
            continue
        j = i
        while j < n and data[j] != 0:
            j += 1
        while j - i > MAX_ITEM:
            lines.append(_item(base + i, data[i:i + MAX_ITEM]))
            i += MAX_ITEM
        if j - i >= 4:
            lines.append(_item(base + i, data[i:j]))
        else:
            short.append("%x:%s" % (base + i, "".join("%02x" % b for b in data[i:j])))
        i = j
    for k in range(0, len(short), 12):
        lines.append("/* bytes " + " ".join(short[k:k + 12]) + " */")
    return lines


def _item(addr, payload):
    if all((32 <= b < 127) or b in (9, 10, 13) for b in payload):
        return 'static const char data_%x[] = "%s";' % (addr, c_escape("".join(chr(b) for b in payload)))
    return "static const unsigned char data_%x[] = {%s, 0x00};" % (addr, ", ".join("0x%02x" % b for b in payload))


RE_CODE_LABEL = re.compile(r"\bLAB_([0-9a-fA-F]+)")


def recover_entry_targets(ifc, monitor_):
    """In a stripped ELF, main() is only passed as a pointer to __libc_start_main
    (`__libc_start_main(&LAB_00101080, ...)`). Ghidra's analysis does not always create a
    function there, and main -- with the IoCs -- is then missing from the export (seen on
    E04 and E05 at -O2). Create a function at every code label the entry points pass on."""
    created = 0
    st = currentProgram.getSymbolTable()
    for ep in st.getExternalEntryPointIterator():
        f = getFunctionAt(ep)
        if f is None:
            continue
        res = ifc.decompileFunction(f, 60, monitor_)
        if res is None or not res.decompileCompleted():
            continue
        for h in sorted(set(RE_CODE_LABEL.findall(res.getDecompiledFunction().getC()))):
            a = toAddr(int(h, 16))
            blk = currentProgram.getMemory().getBlock(a)
            if blk is None or not blk.isExecute() or getFunctionAt(a) is not None:
                continue
            disassemble(a)
            if createFunction(a, None) is not None:
                created += 1
    return created


def main():
    args = getScriptArgs()
    out_path = args[0] if args else currentProgram.getName() + ".c"
    monitor_ = ConsoleTaskMonitor()
    ifc = DecompInterface()
    ifc.openProgram(currentProgram)
    try:
        n = recover_entry_targets(ifc, monitor_)
        if n:
            print("[+] created %d function(s) passed by the entry point (e.g. main)" % n)
    except Exception as e:   # never block the export on this best-effort step
        print("[!] entry-target recovery skipped: %s" % e)
    parts = ["/* decompiled by Ghidra from %s */" % currentProgram.getName()]
    for f in currentProgram.getFunctionManager().getFunctions(True):
        if f.isThunk() or f.isExternal():
            continue
        res = ifc.decompileFunction(f, 60, monitor_)
        if res is not None and res.decompileCompleted():
            parts.append(res.getDecompiledFunction().getC())
        else:
            parts.append("/* %s: decompilation failed */" % f.getName())
    appendix = ["", MARKER]
    for blk in currentProgram.getMemory().getBlocks():
        if blk.getName() not in DATA_SECTIONS or not blk.isInitialized():
            continue
        size = int(blk.getSize())
        raw = getBytes(blk.getStart(), size)
        data = [b & 0xff for b in raw]
        appendix += render_section(blk.getName(), blk.getStart().getOffset(), data)
    fh = open(out_path, "w")
    fh.write("\n\n".join(parts) + "\n" + "\n".join(appendix) + "\n")
    fh.close()
    print("[+] exported %s" % out_path)


main()
