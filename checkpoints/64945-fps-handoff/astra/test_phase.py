"""Synthetic timing and packet fixtures only. No game/pixel execution or target timing."""
import phase_probe as p
from pathlib import Path
import copy,struct,sys,json,subprocess,tempfile
src=Path('armed-A.jq1').read_bytes()
seed=p.decode.parse(src.decode('ascii'))
assert p.analyze([src])['result']=='WIRING_ONLY'
assert p.analyze([Path('armed-A-source.log').read_bytes()])==p.analyze([src])
print('PASS exact linked A site map, 70 events, source and raw lines, wiring only')
def encode(rows):
    lines=['JQ1 begin %d'%len(rows)]
    for i,r in enumerate(rows):
        lines.append('JQ1 %d %d %s %d '%(i,r.gen,r.k,r.tick)+' '.join('%x'%x for x in (r.tid,r.site,*r.d)))
    return ('\n'.join(lines+['JQ1 end %d'%len(rows)])+'\n').encode()
def pack(w):return struct.pack('<%dI'%len(w),*w)
# Minimal parser fixtures. Not executable command streams.
w=[0,0xf0040]*18310
w[28:32]=[0,0x802f0065,0,0]
for k in range(630):w[100+2*k:102+2*k]=[1,0xf022f]
tail=[1,0xf0111,1,0xf0110,1,0xf0063,0x12345678,0xf0010]
h=p.stamp(pack(w));guard=pack(w+tail)
def make(i,benefit=6000000,drift=5,post=0,guardnoise=0,issue=0,overlap=False,late=0):
    masked=i==1
    tag=[1+masked,28,36620,630,*h,*([0xc00070,0xcf007f] if masked else [0,0x18f00ef])]
    command=w.copy();command[28]=3;command[30:32]=tag[-2:]
    command=pack(command+w[28:32]+tail)
    rows=[]
    for gen in range(119,122):
        base=(50+i)*1000000000+(gen-119)*80000000
        # Fixed synthetic issue spans. Only the order and payloads come from archived wiring.
        old=[r for r in seed if r.gen==gen]
        adj=(benefit*masked-drift*(i==2)) if gen==120 else -guardnoise*masked
        end=base+26000000-adj
        gap=1200000+(post if masked and gen==120 else 0)
        bump=issue if masked and gen==120 else 0
        vf=base+(29000000 if overlap else 9000000)
        pts=[base+i,base+999900,base+1000000,base+1001000,base+1002000,base+1002300,base+1002500,
             base+1002600,base+1002800+bump,base+1020000,base+1021000,base+1022000,
             end,end+300,end+gap,end+gap+100,end+gap+200,end+gap+350,end+gap+430,end+gap+500,
             base+1025000,vf-100000,vf,max(vf,end+gap+500)+700+late*masked]
        if gen!=120:pts.pop(1)
        assert len(pts)==len(old)
        for r,t in zip(old,pts):
            rows.append(r._replace(tick=t,d=tag if r.k=='H' else r.d))
    return encode(sorted(rows,key=lambda r:r.tick)),[guard,command,guard]
def case(**kw):
    a,b=map(list,zip(*(make(i,**kw) for i in range(3))))
    # Synthetic interface test. No attestation is written for any actual user log.
    m=dict(schema='JQ1-review-1',source='owner-verified-New3DS',elf_sha256=p.ARM,
        review_ref='SYNTHETIC TEST',input_review_ref='SYNTHETIC TEST',device_profile='simulated',
        null_triplet_ref='SYNTHETIC TEST',recorder_calibration_ref='SYNTHETIC TEST',
        pairwise_limit_ticks=1000,null_span_ticks=500,observer_jitter_ticks=300,log_jitter_ticks=200,
        prespecified=True,same_logging_path=True,arms=[])
    for i in range(3):
        arm=dict(gen=[119,120,121],capture_id='test-'+str(i),variant='ABA'[i],log_sha256=p.digest(a[i]),
                 list_sha256=list(map(p.digest,b[i])),interruption=False,logging_in_interval=False,
                 pending_same_type='unknown')
        for k in ('pose_fx','gpu_inputs','inherited_state'):arm[k]=[p.digest((k+str(j)).encode()) for j in range(3)]
        m['arms'].append(arm)
    return a,m,b
def screen(**kw):
    a,m,b=case(**kw)
    r=p.triple(a)
    return p.classify(r,1000)
a,m,b=case()
assert p.analyze(a)['result']=='INDETERMINATE'
d=p.analyze(a,m,b)
assert d['result']=='OBSERVED_INTERVALS_ONLY' and d['attribution']=='INDETERMINATE_RELAY_OWNERSHIP'
assert d['pattern']=='PRE_P3D_SHORTER' and d['wait']=='SHORTER_PRE_RELAY_WAIT'
assert d['interval_ticks']['return_to_p3d'][0]-d['interval_ticks']['return_to_p3d'][1]==6000000
om=copy.deepcopy(m);om['schema']='JQ1-observed-1'
obs=p.observed(a,om)
assert obs['attribution']=='INDETERMINATE' and obs['intervals'][0]['ticks']['begin']==d['interval_ticks']['begin'][0]
print('PASS strict missing-evidence gate, pre-relay change and exposed-wait conservation')
for args,expected in [
    ({'benefit':0},'NO_DETECTABLE_CHANGE'),({'benefit':500},'NO_DETECTABLE_CHANGE'),
    ({'benefit':1000,'drift':0},'NO_DETECTABLE_CHANGE'),({'benefit':1001},'INDETERMINATE_MIXED'),
    ({'drift':1001},'INDETERMINATE_DRIFT'),({'drift':12000000},'INDETERMINATE_DRIFT'),
    ({'guardnoise':2000},'INDETERMINATE_GUARD'),({'issue':5000},'INDETERMINATE_ISSUE_OR_OBSERVER'),
    ({'benefit':0,'post':80000},'POST_P3D_GAP_CHANGED'),({'post':80000},'INDETERMINATE_MIXED'),
    ({'benefit':-1200000},'INDETERMINATE_MIXED')]:
    assert screen(**args)['pattern']==expected,(args,screen(**args))
assert screen(overlap=True)['wait']=='NO_DETECTABLE_WAIT_CHANGE'
assert screen(late=6500000)['wait']=='UNRESOLVED'
print('PASS no effect, sub-resolution, exact threshold, borderline, drift, moving guards, issue overhead, gap-only, mixed, regression, CPU-hidden and offset wait')
n=0
def bad(fn):
    global n
    try:fn()
    except (ValueError,KeyError,TypeError):n+=1;return
    raise AssertionError('false acceptance')
def trial(x):return p.triple([a[0],x,a[2]])
for i in range(70):
    z=p.decode.parse(a[1].decode())
    bad(lambda:trial(encode(z[:i]+z[i+1:])))
    bad(lambda:trial(encode(z[:i]+[z[i]._replace(gen=123)]+z[i+1:])))
for i,r in enumerate(p.decode.parse(a[1].decode())):
    for j in range(8):
        rows=p.decode.parse(a[1].decode())
        rows[i].d[j]^=1
        bad(lambda:trial(encode(rows)))
    z=p.decode.parse(a[1].decode());z[i]=r._replace(site=r.site+4)
    bad(lambda:trial(encode(z)))
    z=p.decode.parse(a[1].decode());z[i]=r._replace(tid=3)
    bad(lambda:trial(encode(z)))
bad(lambda:trial(a[1]+a[1]))
bad(lambda:p.triple([a[0],a[1],b'header\n'+a[0].replace(b' ',b'  ')]))
bad(lambda:p.triple([a[0],a[1],encode([r._replace(tick=r.tick+444) for r in p.decode.parse(a[0].decode())])]))
bad(lambda:p.triple([a[1],a[0],a[2]]))
print('PASS missing, foreign generation, payload, thread, caller, alias and replay mutations rejected',n)
old=n
em=copy.deepcopy(om);em['arms']=em['arms'][:1];em['arms'][0]['log_sha256']=p.digest(src)
bad(lambda:p.observed([src],em))
bad(lambda:p.observed([src.replace(b'JQ1 ',b'JQ1  ')],em))
for j in [0,1,2]:
    for idx in [0,28,30,31,119,36620,-2,-1]:
        alt=copy.deepcopy(b);words=list(struct.unpack('<%dI'%(len(b[1][j])//4),b[1][j]))
        words[idx]^=1;alt[1][j]=pack(words)
        bad(lambda:p.lists(p.triple(a),alt))
for k,v in [('pairwise_limit_ticks',0),('pairwise_limit_ticks',999),('prespecified',False),('source','emulator'),
            ('elf_sha256','changed'),('recorder_calibration_ref',''),('same_logging_path',False)]:
    alt=copy.deepcopy(m);alt[k]=v;bad(lambda:p.analyze(a,alt,b))
for k,v in [('gen',[118,119,120]),('variant','A'),('interruption',True),('log_sha256','wrong'),
            ('capture_id','test-0'),('logging_in_interval',True),('pending_same_type','found'),('list_sha256',[])]:
    alt=copy.deepcopy(m);alt['arms'][1][k]=v;bad(lambda:p.analyze(a,alt,b))
for k in ('pose_fx','gpu_inputs','inherited_state'):
    for g in range(3):
        alt=copy.deepcopy(m);alt['arms'][1][k][g]=p.digest(b'different');bad(lambda:p.analyze(a,alt,b))
print('PASS phase, guard inputs, bytes, provenance, pending and disturbance mutations rejected',n-old)
# A same-type IRQ that was already pending can project to identical observable bytes.
# Extra or mistyped interrupts are observable and must fail even when renumbered.
z=p.decode.parse(a[1].decode())
k=next(k for k,r in enumerate(z) if r.gen==120 and r.k=='I' and r.d[0]==5)
bad(lambda:trial(encode(z[:k]+[z[k]._replace(tick=z[k].tick-1)]+z[k:])))
assert encode(z)==a[1]
assert p.analyze(a,m,b)['result']=='OBSERVED_INTERVALS_ONLY'
for arm in m['arms']:arm.update(pending_same_type='excluded',producer_ref='synthetic reviewed source')
assert p.analyze(a,m,b)['result']=='CONDITIONAL_ON_EXTERNAL_REVIEW'
print('PASS duplicated IRQ rejected, same-type substitution unidentifiable, identical traces require independent provenance')
with tempfile.TemporaryDirectory(dir='tmp') as f:
    t=Path(f);paths=[t/(s+'.txt') for s in ('A1','B','A2')]
    for k,path in enumerate(paths):
        path.write_bytes(a[k])
        for i,blob in enumerate(b[k]):(t/f'{path.stem}-{119+i}.bin').write_bytes(blob)
    (t/'review.json').write_text(json.dumps(m))
    def cli(*args):
        return subprocess.run([sys.executable,'-B','phase_probe.py',*args],text=True,capture_output=True)
    (t/'origin.json').write_text(json.dumps(om))
    assert json.loads(cli('--observed',t/'origin.json',*paths).stdout)==obs
    assert json.loads(cli(*paths).stdout)['result']=='INDETERMINATE'
    assert json.loads(cli(*paths,t).stdout)['pattern']=='PRE_P3D_SHORTER'
    assert cli(paths[0],paths[1],paths[0]).returncode!=0
    (t/'B-120.bin').write_bytes(b[0][1])
    assert cli(*paths,t).returncode!=0
print('PASS CLI, all deliberately synthetic timing. Total rejected corruptions',n)

