"""Reconcile original Assistant STR segments with independently linked data."""
from collections import Counter
from hashlib import sha256
from pathlib import Path
from struct import unpack_from
import json
import sys
import inspect_sage_animation as align

SCENE = "assistant-introduction-blue-eco-switch"
align.SCENE = SCENE
source,linked,out = map(Path,sys.argv[1:])
raw=source.read_bytes()
assert sha256(raw).hexdigest()=="9cd972f8d3c4baa3257e7f80082d5030bd54cfd7dceaa5031626b75261a14525"
a=unpack_from('<128I',raw)
assert len([s for s in a[64:] if s])==11
rows=[]
counts=Counter()
for i in range(11):
    pos,n=a[i]*2048,a[64+i]
    chunk=raw[pos:pos+n]
    d,k,w=align.load_annotation((linked/f'{SCENE}+{i}-ag.asm').read_text(),chunk)
    assert k.get(0)=='art-group'
    item=[]
    count=align.word(d,12)
    assert 1<=count<16
    for addr in align.unpack(d,32,str(count)+'I'):
        t=k.get(addr-4)
        if t!='art-joint-anim':
            item.append(dict(type=t,addr=addr))
            continue
        b=align.unpack_clip(d,k,addr)
        counts[b['master']]+=1
        item.append(dict(type=t,actor=b['master'],frames=b['nf'],artist_base=b['base'],artist_step=b['step'],
                         joints=b['joints'],eye=b['eye'],blerc=b['blerc'],
                         align_start_m=[v/4096 for v in b['mats'][0][0][12:15]],
                         align_end_m=[v/4096 for v in b['mats'][-1][0][12:15]]))
    rows.append(dict(chunk=i,literal_words=w,items=item))
out.write_text(json.dumps(rows,indent=2)+'\n')
for row in rows:
    print(row['chunk'],[(v.get('actor',v['type']),v.get('frames'),v.get('artist_base'),len(v.get('joints',[]))) for v in row['items']])
print(counts)
