#!/usr/bin/env python3
"""Count original level link types against the generated native manifest."""
from pathlib import Path
from struct import unpack_from
import argparse,re
def words(blob):
    _,llen,version,last=unpack_from('<4I',blob)
    if version not in (2,4):return
    off=0 if version==2 else 16+last
    t=blob[off:off+llen]
    if not t.startswith(b'\xff\xff\xff\xff') or unpack_from('<I',t,8)[0]!=2:return
    p=12
    if t[p]==0:p+=1
    else:
        toggle=False
        while True:
            while True:
                v=t[p];p+=1
                if v!=255:break
                if t[p]==0:
                    p+=1;toggle=not toggle
            toggle=not toggle
            if t[p]==0:
                p+=1;break
    while t[p]!=0:
        flag=t[p];p+=1
        if not flag&128 and flag>9:p-=1
        end=t.index(0,p)
        name=t[p:end].decode()
        p=end+1
        count=0
        while True:
            v=t[p]
            p+=1
            if v&3:
                p+=1
                if v&2:
                    p+=1
                    if v&1:p+=1
            count+=1
            if t[p]==0:
                p+=1;break
        if flag&0x80:
            yield name,count

def dgo(raw):
    n=unpack_from('<I',raw)[0];o=64
    for i in range(n):
        size,name=unpack_from('<I60s',raw,o);end=o+64+size
        a=name.partition(b'\0')[0].decode()
        yield a,raw[o+64:end]
        o=end
    assert o==len(raw)

def streams(raw):
    for i in range(64):
        mode=unpack_from('<I',raw,i*4)[0]
        if not mode:break
        n=unpack_from('<I',raw,256+i*4)[0]
        if n<16:break
        k=mode*2048
        yield str(i),raw[k:k+n]

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('manifest',type=Path);p.add_argument('assets',type=Path)
    p.add_argument('names',nargs='+')
    a=p.parse_args()
    s=a.manifest.read_text().split('gk_type_names[GK_TYPE_COUNT] = {',1)[1].split('};',1)[0]
    compiled=set(re.findall(r'"([^"]+)"',s));assert len(compiled)==572
    unknown=set()
    for n in a.names:
        raw=(a.assets/n).read_bytes()
        start=len(unknown)
        for label,blob in (streams if n.endswith('.STR') else dgo)(raw):
            here=[(t,c) for t,c in (words(blob) or ())]
            if label=='training-vis':
                print('original training-vis: total fixups',sum(v for k,v in here),
                      'missing from native manifest',sum(k not in compiled for k,v in here))
            for t,c in here:
                if t not in compiled and t not in unknown:
                    unknown.add(t)
                    if len(unknown)==49:print('first exceeds old 48-entry runtime budget:',n,label,t, c)
        print(n,len(unknown)-start,'additional uncompiled data types;',len(unknown),'cumulative')
    assert len(unknown)>48
    assert len(unknown)<=192,'new bound must also satisfy the intern table'
if __name__=='__main__':main()
