from pathlib import Path
from difflib import unified_diff
# Minimal anchors reproduced from the tracked 64881 + 64896 source deltas.
pairs={
'gklite_dgo.c':[
('#include "native-str-read-reuse.inc"\n',
'''#include "native-str-read-reuse.inc"
#include "startup-str-prime.inc"

void gk_dgo_startup_str_prime(void)
{
    const uint64_t begin=svcGetSystemTick();
    const unsigned cached=gk_startup_str_prime();
    gk_logf("START QA prime archives=%u/2 ms=%.3f",cached,str_timing_ms(begin));
}
void gk_dgo_startup_str_clear(void)
{
    gk_startup_str_clear();
}
'''),
('''        uint32_t delivered=0;
        if(chunk>=0)
            delivered=gk_str_read_chunk(file_name,chunk,addr,maxlen);''',
'''        uint32_t delivered=0;
        bool cached=false;
        if(chunk>=0)
        {
            cached=gk_startup_str_read(file_name,chunk,addr,maxlen,&delivered);
            if(!cached)delivered=gk_str_read_chunk(file_name,chunk,addr,maxlen);
        }'''),
('''        if(!strcmp(file_name,"NDINTRO.STR")||!strcmp(file_name,"LOGOINTRO.STR"))
            gk_logf("START QA read name=%s chunk=%ld bytes=%lu ms=%.3f",file_name,(long)chunk,(unsigned long)delivered,read_ms);''',
'''        if(!strcmp(file_name,"NDINTRO.STR")||!strcmp(file_name,"LOINTRO.STR"))
            gk_logf("START QA read name=%s chunk=%ld bytes=%lu ms=%.3f source=%s",file_name,(long)chunk,(unsigned long)delivered,read_ms,cached?"ram":"file");''')],
'gklite_dgo.h':[
('void gk_dgo_tail_set_core(int core);','''void gk_dgo_tail_set_core(int core);
/* Prime on the live thread before title audio or loader workers start. */
void gk_dgo_startup_str_prime(void);
void gk_dgo_startup_str_clear(void);''')],
'main.c':[
('''    gk_dgo_tail_set_core(aff_loader_core);
    source_startup_read_request(0u,0u);''',
'''    gk_dgo_tail_set_core(aff_loader_core);
    gk_dgo_startup_str_prime();
    source_startup_read_request(0u,0u);'''),
('''    source_coast_prefetch_discard(true);
    gk_dgo_tail_drain();''',
'''    source_coast_prefetch_discard(true);
    gk_dgo_tail_drain();
    gk_dgo_startup_str_clear();''')]
}

def wire(source):
    new_include=source/'startup-str-prime.inc'
    if new_include.exists() or new_include.is_symlink():
        raise ValueError('Existing startup STR cache; refusing overwrite')
    planned={}
    for name,replacements in pairs.items():
        p=source/name
        if p.is_symlink() or not p.is_file():
            raise ValueError(f'Expected regular source: {p}')
        old=p.read_text()
        for anchor,replacement in replacements:
            if old.count(anchor)!=1:
                raise ValueError(f'Missing or ambiguous anchor: {name}: {anchor.splitlines()[0]}')
            old=old.replace(anchor,replacement,1)
        planned[p]=old
    # Apply only to a fresh disposable source copy. All anchors are checked
    # before any write, and the resulting edits can be captured as one diff.
    inc=Path(__file__).with_name('startup-str-prime.inc')
    with new_include.open('xb') as f:
        f.write(inc.read_bytes())
    for p,new in planned.items():
        p.write_text(new)

if __name__=='__main__':
    from argparse import ArgumentParser
    parser=ArgumentParser(description='Wire pre-audio stock STR cache into a disposable 64904 source copy.')
    parser.add_argument('source',type=Path)
    args=parser.parse_args()
    wire(args.source)
