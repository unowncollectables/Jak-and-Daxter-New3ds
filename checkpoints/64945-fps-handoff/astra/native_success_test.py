"""Paired real game callsites, command equality, ring and relay tests."""
from native_submit import *
assert __debug__
ROUTES=['startup','A','world','D2','B','C']
def start(code,which,**kw):
    t=Native(code,which,**kw).opened()
    assert t.step()=='PENDING' and not t.routes
    t.complete();t.stage='new'
    assert t.key()==1 and not t.routes and t.issued==entries
    return t
def stop(t,expect='PINNED'):
    before=t.routes[:],t.frees[:],len(t.issued),t.bottom(),t.sw,t.apt
    got=t.step()
    assert got==expect,(got,expect,t.errors,t.trace)
    assert before[:-1]==(t.routes,t.frees,len(t.issued),t.bottom(),t.sw)
    if expect=='CLOSED':assert t.apt==before[-1]
def check(t):
    assert t.bottom()==t.pristine and t.u.mem_read(A,N)==OLD and t.u.mem_read(B,N)==ALT
    assert not validate(t),(t.which,validate(t),t.ops[-9:])
    assert not t.fs and len(t.issued)==6 and t.fields()==(32,3,3,0)
    assert not t.read('inFrame') and t.returns==1 and t.read('needSwapTop')
    assert t.trace.count('unloadLevel')==1 and not t.sw and not t.bottoms
    assert not t.errors and t.word(nm['real_mode'])&255
    assert t.batch[1]!=entries[1]
    # The successor command list was built and finalized by this route.
    assert {k for k,_ in t.ops}>=set(PHASES+['shaderProgramConfigure','C3D_TexBind'])
    assert len(t.draws)>50
    assert not any(('rejected' in s or 'unavailable' in s or 'missing original' in s)for s in t.messages),t.messages[-8:]
    if t.which=='world':assert t.word(nm['source_hero_count'])==2
    if t.which!='world':assert len(t.callbacks)==1
    assert not any(t.saw_pending)
def finish(t):
    # No caller may enter while the callback is paused. No old receipt reuse.
    for e in [2,3,0,5]:
        t.irq(e);stop(t,'PENDING')
    t.irq(4,True)
    for pc in [nm['gspPresentBuffer'],0x4d5a68,END]:
        stop(t,'PENDING');t.resume(pc)
    assert t.pending()==(1,0) and t.published[-1]==(0,1-SLOT,B,B,720,0x141)
    for e in [2,3]:
        t.irq(e);stop(t,'PENDING')
    assert not t.bottoms and t.returns==2
    t.consumed();t.ack=True
    if t.which=='world':
        assert t.step()=='PENDING' and t.pending()==(0,1) and t.bottoms==1
        stop(t,'PENDING');t.consumed(1)
    stop(t,'NATIVE');stop(t,'CLOSED')
    assert t.sw==0 and t.issued[3:]==t.batch and not t.errors
def paired(code,which):
    ref=start(code,which);ref.reference();check(ref)
    t=start(code,which)
    result=t.step()
    assert result=='PENDING',(which,result,t.errors,t.routes,t.messages[-5:])
    check(t)
    assert t.routes==['startup','A','BC','world'][:{'startup':1,'A':2,'world':4}.get(which,3)]
    for field in ['batch','command','ops','draws','flush','times','callbacks','assets','frees','ring_results']:
        assert getattr(t,field)==getattr(ref,field),(which,field)
    assert t.u.mem_read(RING,512)==ref.u.mem_read(RING,512)
    assert t.u.mem_read(TARGET,36)==ref.u.mem_read(TARGET,36)
    # Compare every fresh linear allocation including index/vertex/texture data.
    assert t.allocated==ref.allocated
    data=hashlib.sha256();nbytes=0
    for a,n in sorted(t.allocated.items()):
        if a<CMDS+0x400000:continue
        x=t.u.mem_read(a,n)
        assert x==ref.u.mem_read(a,n),(which,hex(a),n)
        data.update(x);nbytes+=n
    pcs={k:hex(v-4) for k,v in t.ops if k in ['C3D_FrameBegin','C3D_FrameEnd','sceneRender']}
    finish(t)
    print('PASS',which,'stage',t.key(),'draws',len(t.draws),'cmd_bytes',len(t.command),'linear-compared',nbytes,
          'mismatches 0','entry sites',pcs,'returns',t.ring_results,'journal posts',t.bottoms)
    print('  command sha256',sha(t.command),'linear sha256',data.hexdigest(),'assets',len(t.assets),'closed',not t.fs)
    return t.assets
if __name__=='__main__':
    print('prior',GEN,'prior destination',hex(A),'actual successor',hex(B),'installed',sha(raw),'log',sha(log))
    c=compile_owner();used=set()
    for k in ROUTES:used.update(paired(c,k))
    for k in sorted(used):print('input',k,sha(asset(k)) if (ARCHIVE/k).exists() else 'absent (stock lookup)')
    print('PASS all native success comparisons')

