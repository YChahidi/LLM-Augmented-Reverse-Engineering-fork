"""
preprocessing — turns raw decompiled pseudo-C into analysable material.

Every stage keeps the line number of what it finds, so an IoC can always be
traced back to the exact line of the input (explainability requirement).

    cleaner        : comment removal (line-preserving), decompiler noise cleanup
    c_literals     : C string / char literal parsing with escape decoding
    splitter       : function-level segmentation of pseudo-C
    stack_strings  : reconstruction of strings built byte-by-byte on the stack
    decoders       : Base64, single-byte XOR, integer-encoded IPs
    data_appendix  : parsing of the data-section dump appended by the decompile step
"""

from dataclasses import dataclass, field


@dataclass
class Candidate:
    """A piece of text recovered from the code, with its provenance."""
    text: str
    line: int                 # 1-based line in the analysed input
    method: str               # plain | concat | base64 | xor | stack | int_ip | data | data_xor ...
    detail: str = ""          # e.g. "key=0x42", "var=local_28"
    function: str = ""        # enclosing function, filled by the extractor

    def as_dict(self) -> dict:
        return {"line": self.line, "method": self.method, "detail": self.detail,
                "function": self.function}
