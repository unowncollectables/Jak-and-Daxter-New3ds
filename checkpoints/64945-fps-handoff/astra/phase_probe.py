"""Exact observer 1fbe3a04 only. There is no route from a JQ1 triplet alone to a causal timing claim."""
from pathlib import Path
from hashlib import sha256
import json,struct,sys
import decode
ROOT=Path(__file__).resolve().parent
HZ=decode.HZ
def digest(b):return sha256(b).hexdigest()
def need(x,why):
    if not x:raise ValueError(why)
def pin(name,h):
    a=(ROOT/name).read_bytes()
    need(digest(a)==h,'changed '+name)
    return a
sites=json.loads(pin('armed-A-sites.json','888ebd07dc7838e6c3e25ccc97a7292f0ef5114692b3bf31e0d0630741a2392c'))
pin('decode.py','f60af6fa61619f239aedd1f1f2c3a6445f723818faad3087b112702cad240cda')
pin('qprobe.c','5a8caf0d06d91deb5cca18b299dd883c924d06a86e7316da5f20a63e7252de54')
pin('sc_core.h','33df708101f5dee56d67b0995ede30596cc2c915c20a19c996d581f63be4986f')
ARM=sites['elf_sha256']
DIMS={'clear_color_bytes':384000,'clear_depth_stencil_bytes':384000,
      'nominal_transfer_source_bytes':384000,'nominal_transfer_output_bytes':288000,'list_bytes':146528}
def read(b):
    text=b.decode('latin1')
    for line in text.splitlines():
        need('JQ1' not in line or line.startswith('JQ1 '),'embedded/torn record')
    d=decode.decode(text,sites)
    z=decode.parse(text)
    need(len(z)<=76 and all(x.tick>0 for x in z),'unexpected count')
    controls=d['controls']
    need(controls[1][:3]==[28,36620,630],'unexpected camera list shape')
    groups=[[x for x in z if x.gen==g] for g in [119,120,121]]
    sig=[];timing=[]
    for g,rows in zip((119,120,121),groups):
        c=controls[{119:0,120:2,121:3}[g]]
        gen,color,depth,slot,dst,mode,cmd,size,words,entries,capacity=c
        need(gen==g and capacity==32 and entries%4==0,'queue capacity or alignment')
        need(words==36620+(4 if g==120 else 0) and size==4*(words+8),'changed list or guard')
        need(mode==0x141 and dst%8==0,'noncanonical top destination or mode')
        # Require matching guard issue topology and PSC1 placement. CPU/IRQ overlap may change.
        one=lambda k:next(x for x in rows if x.k==k)
        irq=[x for x in rows if x.k=='I']
        sig.append((tuple(x.d[0] for x in irq),tuple(x.d for x in rows if x.k in 'QSRWP')))
        sub=[x for x in rows if x.k=='S'];ret=[x for x in rows if x.k=='R']
        need(all(x.tick<y.tick for x,y in zip(sub,ret)),'issue brackets')
        need(sub[0].tick>one('Q').tick and ret[2].tick<one('F').tick,'issue boundary')
        def irqtime(num,end='I'):return next(x.tick for x in rows if x.k==end and x.d[0]==num)
        fill=irqtime(0);p3=irqtime(5);pf=irqtime(4)
        need(irqtime(0,'O')<p3 and irqtime(4,'O')<one('A').tick,'incomplete relay')
        v,a=one('V').tick,one('A').tick
        cuts=[v]+[max(v,q) for q in [p3,pf,one('T').tick,one('X').tick]]+[a]
        parts=[b-a for a,b in zip(cuts,cuts[1:])]
        need(min(parts)>=0 and sum(parts)==a-v,'fence conservation')
        m=dict(issue_to_p3d=p3-sub[1].tick,return_to_p3d=p3-ret[1].tick,clear_to_p3d=p3-fill,
            relay_gap=pf-p3,publication=one('X').tick-pf,p3d_handler=irqtime(5,'O')-p3,
            present=one('T').tick-one('P').tick,clear_issue=ret[0].tick-sub[0].tick,
            list_issue=ret[1].tick-sub[1].tick,transfer_issue=ret[2].tick-sub[2].tick,
            batch=ret[2].tick-one('Q').tick,frame_end=one('F').tick-one('E').tick,
            record=one('E').tick-one('D').tick,begin=a-v,sync=v-one('B').tick,
            submit_to_v=v-ret[1].tick,post_submit=a-ret[1].tick)
        m.update(zip(('begin_pre','begin_gap','begin_present','begin_swap','begin_tail'),parts))
        need(m['post_submit']==m['submit_to_v']+m['begin'],'interval inconsistency')
        timing.append(m)
    c=controls[2]
    intervals=[(c[1],384000),(c[2],384000),(c[6],4194304),(c[9],32*32),
               (controls[0][4],288000),(c[4],288000)]
    for i,(addr,n) in enumerate(intervals):
        need(0<addr<=2**32-n and all(addr+n<=b or b+k<=addr for b,k in intervals[:i]),'buffer alias or overflow')
    tag=next(x for x in z if x.k=='H')
    # Compare canonical numeric events. Whitespace, headers, file paths and log suffixes do not make a new run.
    return dict(base=d,stamp=tag.d,events=z,shape=sig,timing=timing,raw=digest(b),
                emulator=any(s in text.lower() for s in ('azahar','citra','libretro','qemu','emulator')))
def stamp(data):
    a,b=2166136261,0x6a09e667
    for v in data:
        a=(a^v)*16777619&0xffffffff
        b=(((((b<<5)|(b>>27))&0xffffffff)+v)*0x9e3779b1)&0xffffffff
    return [a,b]
def final_bytes(blob,tag,g):
    need(len(blob)==(146528 if g==120 else 146512),'finalized length')
    w=list(struct.unpack('<%dI'%(len(blob)//4),blob))
    need(w[-8:]==[1,0xf0111,1,0xf0110,1,0xf0063,0x12345678,0xf0010],'unexpected termination')
    pos=[];i=draws=0
    while i<len(w)-8:
        h=w[i+1];n=(h>>20)&2047;r=h&1023
        stop=i+2+n+(n&1);last=r+(n if h>>31 else 0)
        need(not h&0xfc00 and n<=255 and stop<=len(w)-8 and last<=1023 and not r<=16<=last,'packet shape')
        if r<=103 and last>=101:
            need(h==0x802f0065,'unknown scissor packet');pos.append(i)
        if r<=0x22f and last>=0x22e:
            need(h in (0xf022e,0xf022f) and w[i]==1,'draw packet')
            draws+=1
        i=stop
    need(i==len(w)-8 and draws==630,'draw count or tail')
    if g!=120:
        need(pos==[28] and w[28]==0,'guard scissor')
        return blob
    need(pos==[28,36620] and w[28:32]==[3,0x802f0065,*tag[6:]] and w[36620]==0,'scissor or restore')
    stock=w[:36620];stock[28:32]=w[36620:36624]
    need(stamp(struct.pack('<36620I',*stock))==tag[4:6],'final list disagrees with H')
    w[30:32]=[0,0]
    return struct.pack('<36632I',*w)
def lists(runs,packets):
    need(len(packets)==3 and all(len(p)==3 for p in packets),'need nine lists')
    baseline=None
    for r,triplet in zip(runs,packets):
        canonical=[final_bytes(buf,r['stamp'],g) for g,buf in zip((119,120,121),triplet)]
        if baseline is None:baseline=canonical
        need(canonical==baseline,'non-scissor bytes or guard changed')
    return True
def triple(raw):
    need(len(raw)==3,'expected A B A')
    runs=list(map(read,raw))
    decode.compare(*(r['base'] for r in runs))
    need(runs[0]['shape']==runs[1]['shape']==runs[2]['shape'],'submission shape or auxiliary IRQ mismatch')
    for i,a in enumerate(runs):
        for b in runs[:i]:
            # Also catch a shifted duplicate or relabelled A. Ignore tag, absolute clock and startup offset.
            key=lambda r:[x.tick-r['events'][0].tick for x in r['events'] if x.k!='H']
            need(key(a)!=key(b),'reused event trace')
    return runs
def classify(runs,limit):
    """Conditional interval screen only. limit = externally bounded pairwise timing error, in ticks."""
    need(type(limit) is int and 0<limit<HZ,'missing or invalid error envelope')
    a,b,c=[r['timing'][1] for r in runs]
    def sign(xs):
        u,v,w=xs;drift=abs(u-w)
        if drift>limit:return 'drift'
        if min(u,w)-v>limit+drift:return 'shorter'
        if v-max(u,w)>limit+drift:return 'longer'
        if max(abs(u-v),abs(w-v))<=limit:return 'flat'
        return 'borderline'
    def status(k,g=1):return sign([r['timing'][g][k] for r in runs])
    s={k:status(k) for k in a}
    pre=('return_to_p3d','issue_to_p3d','clear_to_p3d')
    nuisance=('record','batch','clear_issue','list_issue','transfer_issue','frame_end','p3d_handler','present')
    endpoints=pre+('relay_gap','publication')
    guards=[(g,k) for g in (0,2) for k in endpoints+nuisance if status(k,g)!='flat']
    if guards:effect='INDETERMINATE_GUARD'
    elif any(s[k]=='drift' for k in nuisance+endpoints):effect='INDETERMINATE_DRIFT'
    elif any(s[k]!='flat' for k in nuisance):effect='INDETERMINATE_ISSUE_OR_OBSERVER'
    elif all(s[k]=='shorter' for k in pre) and s['relay_gap']==s['publication']=='flat':effect='PRE_P3D_SHORTER'
    elif all(s[k]=='flat' for k in endpoints):effect='NO_DETECTABLE_CHANGE'
    elif all(s[k]=='flat' for k in pre) and s['publication']=='flat' and s['relay_gap'] in ('shorter','longer'):effect='POST_P3D_GAP_CHANGED'
    else:effect='INDETERMINATE_MIXED'
    fence='UNRESOLVED'
    if all(s[k]=='flat' for k in ('submit_to_v','sync')):
        if all(s[k]=='shorter' for k in ('begin','begin_pre','post_submit')):fence='SHORTER_PRE_RELAY_WAIT'
        elif s['begin']=='flat':fence='NO_DETECTABLE_WAIT_CHANGE'
    return dict(pattern=effect,guard_flags=guards,wait=fence if effect=='PRE_P3D_SHORTER' else 'UNRESOLVED',
        direction=s,interval_ticks={k:[a[k],b[k],c[k]] for k in a},pairwise_limit_ticks=limit)

def textval(v):return isinstance(v,str) and len(v.strip())>0
def hval(h):return isinstance(h,str) and len(h)==64 and all(k in '0123456789abcdef' for k in h) and len(set(h))>1
def provenance(runs,m):
    need(m['source']=='owner-verified-New3DS' and m['elf_sha256']==ARM,'unverified origin or link')
    need(textval(m['review_ref']) and textval(m['device_profile']),'missing external provenance')
    known=decode.parse((ROOT/'armed-A.jq1').read_text())
    ids=set()
    need(len(m['arms'])==len(runs),'wrong run count')
    for r,arm in zip(runs,m['arms']):
        need(not r['emulator'] and [x.tick-known[0].tick for x in known]!=[x.tick-r['events'][0].tick for x in r['events']],'known emulator timing')
        need(textval(arm['capture_id']) and arm['capture_id'] not in ids,'reused identity')
        ids.add(arm['capture_id'])
        need(arm['gen']==[119,120,121] and arm['log_sha256']==r['raw'] and arm['variant']==r['base']['variant'],'wrong binding')
        need(arm['interruption'] is False,'interrupted')
def observed(raw,m):
    need(m['schema']=='JQ1-observed-1' and len(raw) in (1,3),'one full or matched triple only')
    runs=triple(raw) if len(raw)==3 else [read(raw[0])]
    need(runs[0]['base']['variant']=='A','start with A')
    provenance(runs,m)
    return dict(result='DESCRIPTIVE_ONLY',attribution='INDETERMINATE',world=120,ticks_per_second=HZ,
                caution='Time between host markers only. No matched phase/input, overhead or pending relay proof. Do not sum overlapping intervals.',
                intervals=[dict(variant=r['base']['variant'],ticks=r['timing'][1]) for r in runs])
def evidence(runs,manifest,packets):
    """Checks binding to reviewed external measurements. Cannot establish their truth."""
    need(manifest['schema']=='JQ1-review-1' and manifest['elf_sha256']==ARM and manifest['source']=='owner-verified-New3DS','unverified origin or link')
    provenance(runs,manifest)
    for k in ('recorder_calibration_ref','null_triplet_ref','input_review_ref'):
        need(textval(manifest[k]),'missing review '+k)
    limit=manifest['pairwise_limit_ticks']
    need(type(limit) is int and 0<limit<HZ,'calibration missing')
    terms=[manifest[k] for k in ('null_span_ticks','observer_jitter_ticks','log_jitter_ticks')]
    need(all(type(x) is int and x>0 for x in terms) and sum(terms)<=limit,'unbounded noise')
    need(manifest['prespecified'] is True and manifest['same_logging_path'] is True,'uncontrolled instrumentation')
    for i,arm in enumerate(manifest['arms']):
        need(arm['list_sha256']==[digest(b) for b in packets[i]],'list binding')
        need(arm['interruption'] is False and arm['logging_in_interval'] is False,'interrupted or logging during interval')
        for name in ('pose_fx','gpu_inputs','inherited_state'):
            vals=arm[name]
            need(type(vals)==list and len(vals)==3 and all(hval(x) for x in vals) and vals==manifest['arms'][0][name],'unmatched '+name)
        need(arm['pending_same_type'] in ('excluded','unknown'),'pending relay')
        if arm['pending_same_type']=='excluded':need(textval(arm['producer_ref']),'no producer-side review')
    lists(runs,packets)
    return limit
def analyze(raw,manifest=None,packets=None):
    if len(raw)==1:
        a=read(raw[0])
        return dict(result='WIRING_ONLY',variant=a['base']['variant'],events=len(a['events']),shape=DIMS,
            reason='No paired control. JQ1 cannot establish physical provenance, GPU completion identity or intrinsic timing.')
    r=triple(raw)
    if manifest is None or packets is None:
        return dict(result='INDETERMINATE',shape=DIMS,reason='JQ1 alone lacks finalized bytes, dynamic inputs, physical provenance, relay provenance and calibrated disturbance bounds.')
    bound=evidence(r,manifest,packets)
    stats=classify(r,bound)
    stats['shape']=DIMS
    stats['result']='OBSERVED_INTERVALS_ONLY' if any(a['pending_same_type']=='unknown' for a in manifest['arms']) else 'CONDITIONAL_ON_EXTERNAL_REVIEW'
    stats['caveat']='No intrinsic GPU or DMA time. One triplet is exploratory. Treat unknown event ownership as indeterminate.'
    if stats['result']=='OBSERVED_INTERVALS_ONLY':stats['attribution']='INDETERMINATE_RELAY_OWNERSHIP'
    return stats
def main(argv):
    if argv and argv[0]=='--observed':
        need(len(argv) in (3,5),'--observed origin.json A [B A]')
        return observed([Path(a).read_bytes() for a in argv[2:]],json.loads(Path(argv[1]).read_text()))
    need(len(argv) in (1,3,4),'one log, or A B A [review-directory]')
    logs=[Path(p).read_bytes() for p in argv[:3]]
    if len(argv)<4:return analyze(logs)
    folder=Path(argv[3])
    manifest=json.loads((folder/'review.json').read_text())
    blobs=[[(folder/f'{a}-{g}.bin').read_bytes() for g in (119,120,121)] for a in ('A1','B','A2')]
    return analyze(logs,manifest,blobs)
if __name__=='__main__':
    try:print(json.dumps(main(sys.argv[1:]),indent=2))
    except (ValueError,KeyError,TypeError,IndexError,OverflowError,OSError,struct.error,StopIteration) as e:sys.exit('REJECT '+str(e))

