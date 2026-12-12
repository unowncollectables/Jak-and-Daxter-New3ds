#!/usr/bin/env python3
"""Enable the background decoder in a private source-smoke checkout."""
import argparse
import shutil
from pathlib import Path

def insert_once(data, anchor, line):
    if data.count(anchor) != 1:
        raise ValueError(f"expected one insertion anchor: {anchor}")
    return data.replace(anchor, anchor + "\n" + line, 1)

def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("sources", type=Path, help="candidate source directory containing main.c")
    a = ap.parse_args()
    root = Path(__file__).resolve().parent
    sources = a.sources.resolve()
    main = sources / "main.c"
    old = main.read_text()
    decl = "extern bool gk_install_native_background(void);"
    start = '    logLine(gk_install_native_background()?"SOURCE background decoder installed\\n":"SOURCE background decoder unavailable\\n");'
    if decl in old or start in old:
        ap.error("background decoder is already present")
    new = insert_once(old, "extern bool gk_bind_rope_foreground_cache(void);", decl)
    # Insert before foreground binding, but after generated GOAL boot.
    hook = "    const bool rope=gk_bind_rope_foreground_cache();"
    if new.count(hook) != 1:
        ap.error("foreground binding anchor missing")
    new = new.replace(hook, start + "\n" + hook, 1)
    dgo = sources / "gklite_dgo.c"
    linked = dgo.read_text()
    anchor = "static uint32_t type_off_intern(const char* name, int* created)"
    if linked.count(anchor) != 1 or "gk_dgo_find_linked_type" in linked:
        ap.error("unrecognized or already patched DGO type linker")
    addition = """/* Resolve an already linked DGO data type without allocating a type. */
uint32_t gk_dgo_find_linked_type(const char *name)
{
    uint32_t t=gk_type_offset(name);
    if(t)return t;
    for(int i=0;i<intern_type_count;++i)
        if(!strcmp(intern_types[i].name,name))return intern_types[i].type_off;
    return 0;
}
"""
    linked = linked.replace(anchor, addition + "\n" + anchor, 1)
    for name in ("background-collision.h", "background-collision.c",
                 "gk-native-background.c", "gk-native-background-arm.s"):
        if (sources / name).exists():
            ap.error(f"{name} already exists")
    for name in ("background-collision.h", "background-collision.c",
                 "gk-native-background.c", "gk-native-background-arm.s"):
        shutil.copyfile(root / name, sources / name)
    dgo.write_text(linked)
    main.write_text(new)

if __name__ == "__main__":
    main()
