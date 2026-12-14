"""
build_dataset.py — synthetic C samples -> stripped binaries -> decompiled pseudo-C.

This is the step the README describes (Write C -> gcc -> strip -> Ghidra -> JSON)
and that the evaluation must run on: the analyst never sees the C source.

    python pipeline/build_dataset.py [--src synthetic_dataset/samples] [--out data]
                                     [--opt O0|O2] [--backend auto|ghidra|angr]

Samples that include <windows.h> are cross-compiled with mingw-w64 (PE), the
others with gcc (ELF). Outputs:
    data/binaries/<opt>/<name>.(exe|elf)      stripped binaries
    data/decompiled/<backend>-<opt>/<name>.c  pseudo-C + data appendix
"""

import argparse
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def find_ghidra():
    for cand in [os.environ.get("GHIDRA_HOME", ""), "/usr/share/ghidra", "/opt/ghidra"]:
        p = Path(cand) / "support" / "analyzeHeadless"
        if cand and p.exists():
            return p
    return None


def compile_sample(src: Path, out_dir: Path, opt: str) -> Path:
    windows = "windows.h" in src.read_text(errors="ignore")
    cc = "x86_64-w64-mingw32-gcc" if windows else "gcc"
    strip = "x86_64-w64-mingw32-strip" if windows else "strip"
    out = out_dir / (src.stem + (".exe" if windows else ".elf"))
    if not shutil.which(cc):
        raise RuntimeError(f"{cc} not found (apt install {'mingw-w64' if windows else 'gcc'})")
    subprocess.run([cc, f"-{opt}", "-w", "-o", str(out), str(src)], check=True)
    subprocess.run([strip if shutil.which(strip) else "strip", "--strip-unneeded", str(out)], check=True)
    return out


def decompile(binary: Path, out_c: Path, backend: str):
    if backend == "ghidra":
        headless = find_ghidra()
        # recent Ghidra versions run Python scripts through PyGhidra: GHIDRA_PYGHIDRA=1 uses its launcher
        launcher = ([str(headless.parent / "pyghidraRun"), "--headless"] if os.environ.get("GHIDRA_PYGHIDRA") == "1"
                    else [str(headless)])
        with tempfile.TemporaryDirectory() as proj:
            subprocess.run(launcher + [proj, "tmp", "-import", str(binary),
                            "-scriptPath", str(ROOT / "pipeline" / "ghidra"),
                            "-postScript", "ExportForLLM.py", str(out_c.resolve()),
                            "-deleteProject"], check=True, stdout=subprocess.DEVNULL)
    else:
        from pipeline.decompile_angr import decompile as angr_decompile
        out_c.write_text(angr_decompile(str(binary)), encoding="utf-8")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--src", default=str(ROOT / "synthetic_dataset" / "samples"))
    ap.add_argument("--out", default=str(ROOT / "data"))
    ap.add_argument("--opt", default="O0", choices=["O0", "O1", "O2", "Os"])
    ap.add_argument("--backend", default="auto", choices=["auto", "ghidra", "angr"])
    a = ap.parse_args()
    backend = a.backend if a.backend != "auto" else ("ghidra" if find_ghidra() else "angr")
    sys.path.insert(0, str(ROOT))
    bdir = Path(a.out) / "binaries" / a.opt
    ddir = Path(a.out) / "decompiled" / f"{backend}-{a.opt}"
    bdir.mkdir(parents=True, exist_ok=True)
    ddir.mkdir(parents=True, exist_ok=True)
    print(f"[*] backend={backend} opt={a.opt}")
    for src in sorted(Path(a.src).glob("*.c")):
        try:
            b = compile_sample(src, bdir, a.opt)
            decompile(b, ddir / (src.stem + ".c"), backend)
            print(f"  [+] {src.name:28} -> {b.name}  -> {ddir.name}/{src.stem}.c")
        except Exception as e:
            print(f"  [!] {src.name}: {e}")


if __name__ == "__main__":
    main()
