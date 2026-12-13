"""
decompile_angr.py — binary -> pseudo-C (+ data appendix) with angr.

Fallback for machines without Ghidra (pip install angr). Same output format as
pipeline/ghidra/ExportForLLM.py so the rest of the pipeline does not care which
decompiler produced the file.

    python pipeline/decompile_angr.py <binary> <out.c> [--max-funcs N]
"""

import logging
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))
from preprocessing.data_appendix import render  # noqa: E402

DATA_SECTIONS = {".rodata", ".data", ".rdata"}


def decompile(path: str, max_funcs: int = 400) -> str:
    import angr
    logging.disable(logging.CRITICAL)
    p = angr.Project(path, auto_load_libs=False)
    cfg = p.analyses.CFGFast(normalize=True, data_references=True)
    p.analyses.CompleteCallingConventions(cfg=cfg.model, recover_variables=True)
    obj = p.loader.main_object
    chunks = [f"/* decompiled by angr {angr.__version__} from {Path(path).name} */"]
    funcs = [f for f in sorted(cfg.kb.functions.values(), key=lambda f: f.addr)
             if not (f.is_plt or f.is_simprocedure or f.is_alignment)
             and obj.contains_addr(f.addr) and f.size >= 8]
    for f in funcs[:max_funcs]:
        try:
            d = p.analyses.Decompiler(f, cfg=cfg.model)
            if d.codegen and d.codegen.text:
                chunks.append(d.codegen.text)
        except Exception as e:  # one broken function must not kill the export
            chunks.append(f"/* {f.name}: decompilation failed ({type(e).__name__}) */")
    sections = []
    for s in obj.sections:
        if s.name in DATA_SECTIONS and s.memsize:
            sections.append((s.name, s.vaddr, bytes(p.loader.memory.load(s.vaddr, s.memsize))))
    return "\n\n".join(chunks) + "\n" + render(sections)


if __name__ == "__main__":
    if len(sys.argv) < 3:
        print(__doc__)
        sys.exit(1)
    mx = int(sys.argv[sys.argv.index("--max-funcs") + 1]) if "--max-funcs" in sys.argv else 400
    Path(sys.argv[2]).write_text(decompile(sys.argv[1], mx), encoding="utf-8")
    print(f"[+] {sys.argv[1]} -> {sys.argv[2]}")
