#!/usr/bin/env python3
"""Upgrade the combined source smoke checkout, not the older QA image."""
import argparse
from pathlib import Path
import shutil

def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument("source",type=Path)
    src=cli.parse_args().source.resolve()
    root=Path(__file__).resolve().parent
    main_file=src/"main.c"
    s=main_file.read_text()
    anchor="extern bool gk_install_native_background(void);"
    call='    logLine(gk_install_native_cpad()'
    if s.count(anchor)!=1 or s.count(call)!=1 or "gk_install_native_particle_frustum" in s:
        cli.error("expected unmodified combined checkpoint with native background enabled")
    current=src/"gk-native-cpad.c"
    if not current.is_file() or "atan2f(-x,y));" not in current.read_text():
        cli.error("expected prior native pad bridge")
    if (src/"gk-native-frustum.c").exists():
        cli.error("this checkout already has a native frustum file")
    s=s.replace(anchor,anchor+"\nextern bool gk_install_native_particle_frustum(void);",1)
    s=s.replace(call,'    if(gk_install_native_particle_frustum())\n        logLine("SOURCE native particle frustum restored\\n");\n'+call,1)
    shutil.copyfile(root/"gk-native-frustum.c",src/"gk-native-frustum.c")
    current.write_text((root/"gk-native-cpad.c").read_text())
    main_file.write_text(s)

if __name__=="__main__":
    main()
