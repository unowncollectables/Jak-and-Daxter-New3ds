#!/usr/bin/env python3
"""Wire the read-only startup clock into the existing STR dispatch source."""
from argparse import ArgumentParser
from pathlib import Path


def replace_one(text, anchor, replacement):
    if text.count(anchor) != 1:
        raise ValueError(f"expected exactly one original RPC anchor: {anchor}")
    return text.replace(anchor, replacement, 1)


def wire(text):
    marker = "static FILE* str_open_file("
    if "native-startup-clock.inc" in text:
        raise ValueError("startup reader is already wired")
    text = replace_one(text, marker, '#include "native-startup-clock.inc"\n\n'+marker)
    marker = "playstr.id = ee_rd32(msg + 4);"
    text = replace_one(text, marker, marker +
                       "\n                source_startup_note_play(nm,48u,playstr.id);")
    marker = "playstr.active = 0;"
    return replace_one(text, marker, marker+"\n                source_startup_note_stop();")


def main():
    p = ArgumentParser(description=__doc__)
    p.add_argument("original_rpc_source", type=Path)
    p.add_argument("new_rpc_source", type=Path)
    args = p.parse_args()
    result = wire(args.original_rpc_source.read_text(encoding="utf-8"))
    with args.new_rpc_source.open("x", encoding="utf-8", newline="\n") as f:
        f.write(result)


if __name__ == "__main__":
    main()
