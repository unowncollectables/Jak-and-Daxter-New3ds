"""Decode a single private capture against the site map for that exact ELF."""
import json,sys
from pathlib import Path
from statistics import mean
from collections import namedtuple
Row=namedtuple('Row','gen k tick tid site d')
HZ=268123480
def check(ok,msg):
    if not ok:raise ValueError(msg)
def parse(log):
    lines=[x.split() for x in log.splitlines() if x.startswith('JQ1')]
    n=len(lines)-2
    check(0<n<=256 and lines[0]==['JQ1','begin',str(n)] and lines[-1]==['JQ1','end',str(n)],'missing, rejected, repeated or partial capture')
    rows=[]
    for i,x in enumerate(lines[1:-1]):
        check(len(x)==15 and x[:2]==['JQ1',str(i)] and len(x[3])==1,'record width/sequence')
        nums=[int(v,16) for v in x[5:]]
        check(all(0<=v<2**32 for v in nums),'word range')
        r=Row(int(x[2]),x[3],int(x[4]),*nums[:2],nums[2:])
        check(0<r.tick<2**64 and (not rows or 0<r.tick-rows[-1].tick<2*HZ),'ambiguous tick order/gap')
        rows.append(r)
    return rows
def decode(log,m):
    rows=parse(log)
    cpu=rows[0].tid
    relay=next((r.tid for r in rows if r.k=='I'),0)
    check(cpu and relay and cpu!=relay,'thread identities')
    check(list(dict.fromkeys(r.gen for r in rows))==list(range(119,122)) and
          all(a.gen<=b.gen for a,b in zip(rows,rows[1:])),'generation gap/reuse')
    base,color,depth=rows[0].d[1:4]
    check(base and color and depth and abs(color-depth)>=384000,'target buffers')
    signature=[];slots={}; prev=None; out=[]; identity=None
    for g in range(119,122):
        z=[r for r in rows if r.gen==g]
        def valid(ok,msg):check(ok,f'world {g}: '+msg)
        c=[r for r in z if r.tid==cpu]
        h=[r for r in z if r.tid==relay]
        pattern='DHEQSRSRSRFBVA' if g==120 else 'DEQSRSRSRFBVA'
        valid(len(c)+len(h)==len(z) and ''.join(r.k for r in c)==pattern,'split, foreign submit or phase ordering')
        valid(z[0]==c[0] and z[-1]==c[-1] and z[-1].tick-z[0].tick<2*HZ,'crossed acquisition')
        for r in z:
            valid(r.site==m.get(r.k,0),'unknown caller '+r.k)
            valid(r.tid==(relay if r.k in 'IOWPTX' else cpu),'thread mix')
        for r in c:
            if r.k in 'DEFBVA':
                nxt=int(r.k in 'BVA')
                valid(r.d[:4]==[g+nxt,base+g-119+nxt,color,depth] and not any(r.d[5:]) and
                      ((r.d[4]>0)==(r.k=='E')),'fallback, target or outer frame')
        if g==120:
            tag=c.pop(1)
            arm,pos,words,draws,ha,hb,lo,hi=tag.d
            valid(arm in (1,2),'unpaired gate code '+str(pos))
            valid(tag.site==0 and tag.tid==cpu and pos%2==0 and 0<=pos<=words-4 and
                  words%2==0 and 1024<=words<0xc0000 and 512<=draws<=words//2 and
                  c[1].d[4]==words+4,'packet bounds or inconsistent FrameEnd')
            valid((lo,hi)==((0,(399<<16)|239) if arm==1 else ((192<<16)|112,(207<<16)|127)),'rectangle')
            signature.append([pos,words,draws,ha,hb])
        d,e,q,s0,r0,s1,r1,s2,r2,f,b,v,a=c
        queue,entries,count,cur,last,cb,cap,pad=q.d
        valid(queue==m['queue'] and entries and count==3 and cur==last==pad==0 and cb==m['finish'] and cap>=3,'queue identity/count/cursor')
        for j,r in enumerate([r0,r1,r2]):
            valid(r.d==[entries+32*j]+[0]*7,'entry or failed submit')
        valid(s0.d==[0x01000102,color,0x203040ff,color+384000,depth,0,depth+384000,0x02010201],'unexpected clear')
        cmd,size=s1.d[1:3]
        valid(s1.d==[0x01000101,cmd,size,0,0,0,0,0] and cmd and cmd%8==0 and
              0<4*e.d[4]<=size<=4194304 and size%8==0,'unexpected command list')
        if g==120:valid(size==4*((words+4+8+3)&~3),'unexpected list tail or padding')
        dst=s2.d[2]
        valid(dst and dst not in [color,depth] and s2.d==[0x01000103,color,dst,0x019000f0,0x019000f0,4096,0,0],'transfer shape')
        # PSC1 does not advance this SDK queue. Admit at most one paired PSC1 during the clear.
        aux=[r for r in h if r.k in 'IO' and r.d[0]==1]
        if aux:
            valid(len(aux)==2 and aux[0].k=='I' and aux[1].k=='O' and h.index(aux[0]) in (0,2) and h.index(aux[1])==h.index(aux[0])+1 and aux[0].tick>s0.tick and all(r.d==[1]+[0]*7 for r in aux),'foreign PSC1')
            h=[r for r in h if r not in aux]
        valid(''.join(r.k for r in h)=='IOIOIWPTXO','unexpected relay or missing nested publication')
        fill,fo,p3,po,pp,w,p,t,x,tail=h
        valid(all(r.d==[j]+[0]*7 for r,j in zip([fill,fo,p3,po,pp,tail],[0,0,5,5,4,4])),'stale/foreign relay')
        valid(s0.tick<fill.tick and r2.tick<p3.tick and fo.tick>r2.tick and po.tick<pp.tick,'relay not attributable to completed issue batch')
        slot,left,right,stride,mode=p.d[:5]
        valid(not any(w.d+t.d+x.d+p.d[5:]) and slot in (0,1) and slot!=prev and left==right==dst and
              stride==720 and mode in (0x141,0x341),'pending, stereo or wrong top publication')
        valid(slots.setdefault(slot,dst)==dst and len(set(slots.values()))==len(slots),'ambiguous destination reuse')
        prev=slot
        signature.append([g,color,depth,slot,dst,mode,cmd,size,e.d[4],entries,cap])
        key=entries,cap,cmd,mode
        if identity is None:identity=key
        valid(key==identity,'changed queue, command buffer or mode')
        # Exclusive partition of the following Begin only. Never sum overlapping intervals.
        cuts=[v.tick]+[max(v.tick,r.tick) for r in (p3,pp,t,x)]+[a.tick]
        parts=[j-i for i,j in zip(cuts,cuts[1:])]
        valid(min(parts)>=0 and sum(parts)==a.tick-v.tick,'fence conservation')
        metrics=dict(zip(('before_p3d','p3d_to_ppf','ppf_to_present_return','present_to_swap_return','after_swap'),parts))
        metrics.update(psc0_to_p3d=p3.tick-fill.tick,sync=v.tick-b.tick,begin=a.tick-v.tick,list_enter_to_p3d=p3.tick-s1.tick,
                       list_return_to_p3d=p3.tick-r1.tick,transfer_return_to_p3d=p3.tick-r2.tick,
                       relay_gap=pp.tick-p3.tick,ppf_to_swap_return=x.tick-pp.tick,
                       end_cpu=f.tick-e.tick,clear_enter_to_psc0=fill.tick-s0.tick)
        out.append(dict(world=g,next_outer=a.d[1],command_bytes=size,ms={k:round(v*1000/HZ,6) for k,v in metrics.items()}))
    core=out[1:-1]
    return dict(variant='AB'[arm-1],controls=signature,scope='observed host API and relay intervals only, boundary generations excluded',
                mean_ms={k:round(mean(r['ms'][k] for r in core),6) for k in core[0]['ms']},rows=core)
def compare(first,masked,last):
    runs=(first,masked,last)
    check([x['variant'] for x in runs]==['A','B','A'],'require separate full, masked, full captures')
    check(first['controls']==masked['controls']==last['controls'],'unmatched command stream, guard sizes, transfer or addresses')
    a,b,c=[x['mean_ms'] for x in runs]
    out={}
    for key in ('list_return_to_p3d','psc0_to_p3d','relay_gap','ppf_to_swap_return','begin','before_p3d','p3d_to_ppf','after_swap'):
        out[key]=dict(full_1=a[key],masked=b[key],full_2=c[key],
                      full_spread=round(abs(a[key]-c[key]),6),full_mean_minus_masked=round((a[key]+c[key])/2-b[key],6))
    return dict(scope='world 120 only, relay intervals in ms. Changing pixels can affect depth and effects. No FPS inference.',intervals=out)
if __name__=='__main__':
    try:
        check(len(sys.argv) in (3,5),'decode.py sites.json log [masked-log second-full-log]')
        m=json.loads(Path(sys.argv[1]).read_text())
        logs=[Path(p).read_text('latin1') for p in sys.argv[2:]]
        check(len(set(tuple(s for s in log.splitlines() if s.startswith('JQ1')) for log in logs))==len(logs),'reused capture')
        runs=[decode(log,m) for log in logs]
        print(json.dumps(runs[0] if len(runs)==1 else compare(*runs),indent=2))
    except (ValueError,IndexError,KeyError,OSError) as e:sys.exit('REJECT '+str(e))

