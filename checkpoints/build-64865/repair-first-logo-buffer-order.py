#!/usr/bin/env python3
"""Extend the checked 7→8 stale startup-queue repair to original 0→1 only."""
from argparse import ArgumentParser
from pathlib import Path


def one(text, original, replacement):
    if text.count(original) != 1:
        raise ValueError(f"unexpected original guard: {original}")
    return text.replace(original, replacement, 1)


def patch(src):
    beg=src.index("void gk_source_logo_playback_queue(uint32_t ctl)\n{")
    end=src.index("\n}\n",beg)+2
    fn=src[beg:end]
    check="    if(source_actor_word(rec0+16u)!=nm||source_actor_word(rec1+16u)!=nm||"
    fn=one(fn,check,
           "    const uint32_t old_part=source_actor_word(rec0+24u);\n"
           "    const uint32_t next_part=source_actor_word(rec1+24u);\n"
           "    if(!((old_part==0u&&next_part==1u)||(old_part==7u&&next_part==8u)))return;\n"
           +check)
    fn=one(fn,"\n       source_actor_word(rec0+24u)!=7u||source_actor_word(rec1+24u)!=8u||","")
    fn=one(fn,"if(part==7u&&status","if(part==old_part&&status")
    fn=one(fn,"if(part==8u&&status","if(part==next_part&&status")
    fn=one(fn,
           'gk_logf("SOURCE original logo chunk 8 promoted ahead of its stale older playback part");',
           'gk_logf("SOURCE original logo chunk %lu promoted ahead of its stale older playback part",\n'
           '            (unsigned long)next_part);')
    return src[:beg]+fn+src[end:]


def main():
    cli=ArgumentParser(description=__doc__)
    cli.add_argument("original_gklite_c",type=Path)
    cli.add_argument("new_gklite_c",type=Path)
    a=cli.parse_args()
    changed=patch(a.original_gklite_c.read_text())
    with a.new_gklite_c.open("x",newline="\n") as f:
        f.write(changed)


if __name__=="__main__":
    main()
