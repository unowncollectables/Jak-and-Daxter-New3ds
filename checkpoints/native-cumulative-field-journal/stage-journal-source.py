#!/usr/bin/env python3
"""Stage the approved stock-state Field Journal into a disposable native source tree."""
import argparse
import hashlib
from pathlib import Path
import shutil
import subprocess
import tempfile

OLD = "        const bool gameplay=!startup&&!authored&&mode==UINT32_MAX&&source_render_world(film_time);"
NEW = """        const bool gameplay=!startup&&!authored&&mode==UINT32_MAX&&source_render_world(film_time);
        // The original pause/save controller owns input and writes. The Journal
        // only mirrors committed UI state; never paint over startup or film.
        extern bool gk_source_field_journal(void);
        extern bool gk_source_journal_prompt_active(void);
        extern void gk_source_journal_invalidate(void);
        const bool journal_prompt=!startup&&!authored&&gk_source_journal_prompt_active();
        if(!gameplay&&!journal_prompt)
            gk_source_journal_invalidate();
        else if(journal_prompt||(frames&7u)==0)
            (void)gk_source_field_journal();"""

HASHES = {
    "journal_art.raw": "2e70c6776ae101f561baedc7056971d4059b985646c11e79b6143824551e97e9",
    "native_autosave_notice.raw": "2ec717ca2b721a0c312c0c906db4f40bc96b734fe468a0bf0b473c4301f67a52",
    "native_autosave_wait.raw": "f59ee2f92357299c271084a70345bb363d69e76140b0ab50056604efa9d3830c",
}

def receive(src, repo, art, fonts):
    main=src/"main.c"
    text=main.read_text()
    if text.count(OLD)!=1 or "gk_source_field_journal" in text:
        raise ValueError("expected one unmodified original recovery gameplay anchor")
    base=repo/"tools/jak-integrated-gameplay-checkpoint"
    save=repo/"native-first-autosave-new3ds-wording"
    controls=repo/"source-only-native-journal-controls"
    prompt=repo/"source-only-native-journal-save-prompt"
    names=("native-source-journal.c","native-source-journal-art.s","journal_art_geometry.h")
    locals_=(*names,"native-source-progress-panel.inc","native-progress-glyphs.h",*HASHES)
    if any((src/n).exists() for n in locals_):
        raise ValueError("refusing to overwrite existing Journal inputs")
    for n, h in HASHES.items():
        if hashlib.sha256((art/n).read_bytes()).hexdigest()!=h:
            raise ValueError(f"wrong approved artwork: {n}")
    with tempfile.TemporaryDirectory(prefix="jak-journal-stage-") as tmp:
        root=Path(tmp)
        out=root/"source"
        out.mkdir()
        for n in names:
            shutil.copyfile(base/n,out/n)
        for p in (save/"native-source-journal-art.s.patch",save/"native-source-journal.c.patch",
                  controls/"native-source-journal.c.diff",prompt/"native-source-journal.c.diff"):
            subprocess.run(["patch","--batch","--forward","--fuzz=0","-p1"],cwd=root,
                           input=p.read_bytes(),check=True,stdout=subprocess.DEVNULL)
        shutil.copyfile(controls/"native-source-progress-panel.inc",out/"native-source-progress-panel.inc")
        subprocess.run(["python3","-B",str(controls/"make-native-progress-glyphs.py"),
                        str(fonts/"eczar/Eczar_700Bold.ttf"),str(fonts/"dm-sans/DMSans_400Regular.ttf"),
                        str(out/"native-progress-glyphs.h")],check=True)
        for n in HASHES:
            shutil.copyfile(art/n,out/n)
        f=out/"native-source-journal.c"
        s=f.read_text()
        ownership="    static bool live;\n"
        hook="bool gk_source_field_journal(void)\n{\n"
        assert s.count(ownership)==s.count(hook)==1
        s=s.replace(ownership,"").replace(hook,"""static bool live;

void gk_source_journal_invalidate(void)
{
    live=false;
}

"""+hook)
        receipt="    gfxScreenSwapBuffers(GFX_BOTTOM,false);\n    live=true;"
        assert s.count(receipt)==1
        s=s.replace(receipt,"""    gfxScreenSwapBuffers(GFX_BOTTOM,false);
    if(!live||lastscore!=score||lastpage!=page)
        gk_logf("SOURCE Field Journal presented area=%u cells=%d orbs=%d flies=%d",page,c,o,f);
    live=true;""")
        f.write_text(s)
        for n in locals_:
            with (src/n).open("xb") as sink:
                sink.write((out/n).read_bytes())
    main.write_text(text.replace(OLD,NEW))

def main():
    p=argparse.ArgumentParser(description=__doc__)
    for arg in ("source","repo","art","fonts"):
        p.add_argument(arg,type=Path)
    a=p.parse_args()
    try:
        receive(*(getattr(a,x).resolve() for x in ("source","repo","art","fonts")))
    except (OSError,ValueError,subprocess.CalledProcessError) as e:
        p.error(str(e))

if __name__=="__main__":
    main()
