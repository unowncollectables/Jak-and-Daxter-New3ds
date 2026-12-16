#!/usr/bin/env python3
"""Convert the staged Journal to loading its three named ZIP files."""
from argparse import ArgumentParser
from pathlib import Path
import hashlib
import shutil

ASSETS={
    "journal_art.raw":("field-journal.raw", "2e70c6776ae101f561baedc7056971d4059b985646c11e79b6143824551e97e9"),
    "native_autosave_notice.raw":("autosave-notice.raw", "2ec717ca2b721a0c312c0c906db4f40bc96b734fe468a0bf0b473c4301f67a52"),
    "native_autosave_wait.raw":("autosave-wait.raw", "f59ee2f92357299c271084a70345bb363d69e76140b0ab50056604efa9d3830c"),
}
DECL='''extern const uint8_t gk_source_journal_art[];
extern const uint8_t gk_source_journal_art_end[];
extern const uint8_t gk_original_autosave_notice_art[];
extern const uint8_t gk_original_autosave_notice_art_end[];
extern const uint8_t gk_original_autosave_wait_art[];
extern const uint8_t gk_original_autosave_wait_art_end[];'''
BOOT="    gk_dgo_tail_set_core(aff_loader_core);"
SIZE='''    const size_t required=PAGE_BYTES+5*AREA_BYTES+LOCK_BYTES+10*DIGIT_W*DIGIT_H;
    if((size_t)(gk_source_journal_art_end-gk_source_journal_art)!=required)return false;'''

def one(text, old, new):
    if text.count(old)!=1:
        raise ValueError(f"expected one anchor: {old.splitlines()[0]}")
    return text.replace(old,new,1)

def wire(src, sdroot, recovered_boot=False):
    # Both input and output are the isolated candidate, not the user's SD.
    folder=sdroot/"jak3ds/journal"
    main=src/"main.c"
    journal=src/"native-source-journal.c"
    inc=src/"field-journal-package-art.inc"
    assembly=src/"native-source-journal-art.s"
    if folder.exists() or inc.exists() or not assembly.is_file():
        raise ValueError("expected fresh staging with the embedded Journal overlay installed")
    c=one(journal.read_text(),DECL,'#include "field-journal-package-art.inc"')
    c=one(c,SIZE,'    if(!journal_art_ready)return false;')
    for ident in ("gk_original_autosave_wait_art","gk_original_autosave_notice_art"):
        c=one(c,f'    const bool {"waiting" if "_wait_" in ident else "confirm"}=native_autosave_{"write_active(info)" if "_wait_" in ident else "notice_active()"}&&\n        (size_t)({ident}_end-{ident})==272u*134u*3u;',f'    const bool {"waiting" if "_wait_" in ident else "confirm"}=native_autosave_{"write_active(info)" if "_wait_" in ident else "notice_active()"};')
    boot='	int menu_input = 0;' if recovered_boot else BOOT
    m=one(main.read_text(),boot,boot+'''
    extern bool gk_source_journal_load_packaged_assets(void);
    (void)gk_source_journal_load_packaged_assets();''')
    for n,(_,h) in ASSETS.items():
        if hashlib.sha256((src/n).read_bytes()).hexdigest()!=h:
            raise ValueError(f"unexpected approved artwork: {n}")
    include=Path(__file__).with_name("field-journal-package-art.inc")
    data=include.read_bytes()
    folder.mkdir(parents=True, exist_ok=False)
    for n,(target,_) in ASSETS.items():
        shutil.copyfile(src/n,folder/target)
    with inc.open("xb") as out:
        out.write(data)
    main.write_text(m)
    journal.write_text(c)
    # Keep the original stage input bytes intact; remove only its now-unused
    # assembly linker shim from this disposable checkout.
    assembly.rename(assembly.with_suffix(".disabled"))

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument("disposable_source",type=Path)
    p.add_argument("disposable_sd_staging",type=Path)
    p.add_argument("--recovered-overlay-boot",action="store_true",help="Use the earlier recovered native boot anchor, not the 64904-style loader anchor")
    a=p.parse_args()
    try:
        wire(a.disposable_source, a.disposable_sd_staging, a.recovered_overlay_boot)
    except (OSError, ValueError) as exc:
        p.error(str(exc))

if __name__=="__main__":
    main()
