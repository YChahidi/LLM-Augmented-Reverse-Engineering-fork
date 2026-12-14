Ten small benign functions (S01–S10) compiled with GCC 14.2 (x86-64, -O0, stripped) and exported by
`pipeline/ghidra/ExportForLLM.py` under **Ghidra 12.2 PUBLIC through PyGhidra 3.2.0** — the first run of
the export script in a real Ghidra (team review of 14 Dec 2026, revision 2b1d69c).

S06, S07, S09 and S10 only *return* an IP, a domain or a URL: at 2b1d69c they were mapped to T1071 (C2)
with MEDIUM risk although no network call exists. `tests/test_mitre.py` keeps them as regression cases:
indicators reported, no behavioural technique.
