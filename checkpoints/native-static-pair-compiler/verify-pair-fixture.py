#!/usr/bin/env python3
"""Check the ARM compiler output for pair-fixture.gc, without game assets."""
import re
import sys
from pathlib import Path

def one(regex, text):
    m = re.findall(regex, text, flags=re.M | re.S)
    if len(m) != 1:
        raise ValueError("missing or ambiguous compiler fixture output")
    return m[0]

def verify(assembly, manifest):
    raw = one(r"^gk_static_image:\n(.*?)^\s*\.global gk_static_image_end", assembly)
    words = [int(word, 16) for word in re.findall(r"^\s*\.word (0x[\da-fA-F]+)$", raw, re.M)]
    symbols = {}
    for word, name in re.findall(r'\{\s*(\d+),\s*1,\s*"([^"]+)"\s*\}', manifest):
        offset = int(word)
        if offset >= len(words) or offset in symbols:
            raise ValueError("static symbol relocation aliases another word or is out of bounds")
        symbols[offset] = name

    def literal(fname):
        function = one(rf"^gkfn_audit_title_status_{fname}:\n(.*?)^\s*\.size gkfn_audit_title_status_{fname},", assembly)
        return int(one(r"^\s*ldr r0, =(0x[\da-fA-F]+)$", function), 16)

    def pair(ptr):
        off = ptr - 0xc002
        if off < 0 or off & 15 or off // 4 + 1 >= len(words):
            raise ValueError("expected aligned, in-bounds, tagged static pair")
        return off // 4

    visited = set()
    for label, expected in (("a", ("audit-loaded", "audit-active")),
                            ("b", ("audit-active", "audit-loaded"))):
        ptr = literal(label)
        for idx, symbol in enumerate(expected):
            cell = pair(ptr)
            if cell in visited or symbols.get(cell) != symbol:
                raise ValueError("expected distinct cells with original car symbol order")
            visited.add(cell)
            if idx == len(expected) - 1:
                if symbols.get(cell + 1) != "_empty_":
                    raise ValueError("unlinked empty-list tail")
            else:
                if cell + 1 in symbols:
                    raise ValueError("expected an ordinary static cdr pointer")
                ptr = words[cell + 1]
    string = (literal("string") - 0xc004) // 4
    if string in visited or not (0 <= string < len(words) - 1) or words[string + 1] != 18:
        raise ValueError("independent string was changed or aliases a pair")
    return len(visited)

if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("usage: verify-pair-fixture.py FIXTURE.s FIXTURE.h")
    try:
        count = verify(Path(sys.argv[1]).read_text(), Path(sys.argv[2]).read_text())
    except (ValueError, OSError) as exc:
        sys.exit(f"Static-pair regression: {exc}")
    print(f"Verified {count} distinct ARM static pair cells, cdr links, and a separate string.")
