"""Private pending-display regressions. No running game, system events or saves."""
from hot_fixture import *
from collections import Counter
from itertools import permutations
assert __debug__
def check_sources():
    src=base.parent/'jak-64938-fix/orb/source'
    for fn,h in [('main.c','a62191171e36a35f0d18650ccf710a841a794326f688c5b23f302878c8a9e204'),
        ('native-source-world.inc','290e7f2c66b4db5657ddd8cd89388c62693371c8a4f4fceb8847dee2e69f9185')]:
        assert sha((src/fn).read_bytes())==h
        print(fn,h)
    print('generation',GEN,'dst',hex(A),'safe alternate',hex(B))
    print('ELF',sha(raw),'frame trace',sha(log))
    print('expected rotated BGR',len(BGR),sha(BGR))
    print('synthetic authority required. No device observation.')
def suite(code):
    total=Counter()
    def create(f='atlas',authority=True):return Trial(code,f,authority).opened()
    def check(t,expected):
        got=t.step()
        assert got==expected,(got,expected,t.trace,t.events,t.published)
        assert t.issued==entries and not t.read('inFrame') and t.u.mem_read(A,N)==OLD
        if not t.sw:assert t.u.mem_read(B,N)==ALT
        total[got]+=1
    def terminal(t,expected):
        check(t,expected)
        before=(t.world,t.sw,t.trace.copy(),t.frees.copy(),t.published.copy(),t.seen)
        check(t,'PINNED' if expected=='PINNED' else 'CLOSED')
        assert RESULT[t.call('hot_open',STATE,REQ)]==('PINNED' if expected=='PINNED' else 'CLOSED')
        assert before==(t.world,t.sw,t.trace,t.frees,t.published,t.seen)
    def valid_sw(t):
        assert t.world==t.sw==1 and t.trace[-2:]==['raster','swap']
        assert t.published==[(0,SLOT,A,A,720,0x141),(0,1-SLOT,B,B,720,0x141)]
        assert t.flush==[(B,N),(0x30120000,230400)] and t.pending()==(1,0)
        assert bytes(t.u.mem_read(B,N))==BGR and t.u.mem_read(A,N)==OLD
        assert t.trace.count('stock-sync')==int(t.fail!='rejected')
        assert t.trace.count('clear')==int(t.fail!='rejected')
        assert t.trace.count('unloadLevel')==({'geometry':2,'rejected':0}.get(t.fail,1))
        expect=[] if t.fail=='rejected' else [X+j*16 for j in range(8)]
        if t.fail=='geometry':expect+=[X+0x1000+j*16 for j in range(4)]
        assert sorted(t.frees)==expect
        assert t.key()=={'rejected':1,'camera':2}.get(t.fail,0)
        assert t.word(nm['source_world_rejected'])==(0 if t.fail=='camera' else 2)
    for index,val in [(0,0),(1,0),(2,0),(3,2),(4,1),(5,0),(6,0),(7,A),(7,A+4),
                      (7,A-N+1),(7,A+N-1),(7,0xffffffff),(6,0xfffffffc),(8,0),(9,0)]:
        t=Trial(code,'atlas',True)
        t.w(REQ+4*index,val)
        assert RESULT[t.call('hot_open',STATE,REQ)]=='PINNED'
        check(t,'PINNED');t.intact()
    print('PASS 15 invalid requests including coincident, overlapping and wrapped output ranges')
    # Real linked false branch, with a mocked gs_raster_frame input.
    t=create();t.irq(0);t.irq(5)
    assert t.fields()[-1]==2 and not t.poll()
    t.u.reg_write(UC_ARM_REG_SP,0xc60000);t.u.reg_write(UC_ARM_REG_R0,0)
    t.w(0xc60000+196,FRAME);t.w(0xc60000+168,0)
    t.segment(0x4c1ed8,0x4c1f94)
    assert t.u.mem_read(A,N)==BGR and t.u.mem_read(B,N)==ALT and t.published[0][2]==A
    print('stock false negative control at 2/3: live dst',hex(A),'bytes written',N,'different',sum(x!=0xa5 for x in BGR))
    for f in ['atlas','geometry','camera','rejected']:
        t=create(f)
        if f=='rejected':t.w(nm['source_world_rejected'],2)
        check(t,'PENDING')
        for e in [2,3,0,5]:
            t.irq(e);check(t,'PENDING');t.intact()
        t.irq(4,True)
        for stop in [nm['gspPresentBuffer'],0x4d5a68,END]:
            check(t,'PENDING');t.intact()
            assert t.call('hot_open',STATE,REQ)==0
            t.resume(stop)
        assert t.pending()==(1,0)
        for e in [3,2]:t.irq(e);check(t,'PENDING');t.intact()
        t.consumed();t.ack=True
        terminal(t,'SOFTWARE');valid_sw(t)
        print('PASS',f,' '.join(t.trace),'world',t.key(),'frees',len(t.frees),'A unchanged; B mismatches 0')
    # 8 different cancel points including queue completion, pointer flip,
    # posted but not serviced, and late cancellation before release.
    for index in range(8):
        t=create()
        for j,stim in enumerate([lambda:None,lambda:t.irq(0),lambda:t.irq(5),lambda:t.irq(4,True),
            lambda:t.resume(nm['gspPresentBuffer']),lambda:t.resume(),lambda:t.irq(2),lambda:t.irq(3)]):
            stim();t.cancel=j==index;check(t,'PENDING');t.intact()
        t.cancel=False;t.consumed();t.ack=True
        terminal(t,'CANCELLED');t.intact()
    print('PASS 8 one-shot precommit cancellations latched; retained old and never invoked loader or fallback')
    # Failures after commit. Do not restore old or retry the load.
    for f in ['atlas','geometry','camera']:
        t=create(f);t.complete()
        t.after=lambda a:setattr(a,'cancel',True)
        terminal(t,'LATE_CANCEL')
        assert t.world==1 and not t.sw and t.key()==(2 if f=='camera' else 0)
        for screen in [0,1]:
            t=create(f);t.complete()
            t.after=lambda a:a.w(GSP+512+64*screen,0x101)
            check(t,'PENDING');assert t.state()==4 and t.world==1 and t.sw==0
            check(t,'PENDING');t.consumed(screen)
            terminal(t,'SOFTWARE');valid_sw(t)
    print('PASS 3 cancellations during load, 6 interrupted fallback retries on top/bottom pending; loader ran once')
    t=create('geometry');t.complete();t.after=lambda a:a.w(GSP+576,0x101)
    check(t,'PENDING');t.cancel=True;t.consumed(1);terminal(t,'LATE_CANCEL')
    assert t.world==1 and not t.sw and t.key()==0
    t=create('native');t.complete();terminal(t,'NATIVE')
    assert t.world==1 and not t.sw
    print('PASS cancel during deferred SW, synthetic native true edge never entered SW')
    # Every possible order of the three qualifying events, retaining full
    # control over swapped/stale labels. No on-device provenance is inferred.
    for seq in permutations((0,5,4)):
        t=create()
        for e in seq:t.irq(e)
        if seq==(0,5,4):
            check(t,'PENDING');t.intact()
        else:terminal(t,'PINNED');t.intact()
    t=create();t.irq(0);t.irq(5);t.irq(6);terminal(t,'PINNED');t.intact()
    states=[]
    for label in ['current','same-type stale']:
        t=create(authority=False);t.irq(0);t.irq(5);t.irq(4);t.consumed();t.ack=True;t.irq(2);t.irq(3)
        terminal(t,'PINNED');t.intact()
        states.append((t.fields(),t.pending(),t.counters(),t.published,t.trace))
    assert states[0]==states[1]
    print('PASS 6 orders + foreign DMA; current and stale PPF indistinguishable and both PINNED without authority')
    for bit in [1,2,4,8,16,32,256]:
        t=create();t.complete();t.corrupt=bit;terminal(t,'PINNED');t.intact()
    for i in [0,1,2,3,4,5,6,8]:
        t=create();t.complete();t.tag[i]+=1;terminal(t,'PINNED');t.intact()
    for k in ['rights','extra','descriptor','lost-queue','reset','withdraw','backbuffer','counter','owner','route']:
        t=create();t.complete()
        if k=='rights':t.u.mem_write(nm['gspGpuRight'],b'\0')
        if k=='extra':t.extra=True
        if k=='descriptor':t.w(STORE+72,B)
        if k=='lost-queue':t.w(nm['curQueue'],Q+128)
        if k=='reset':t.call('C3Di_AptEventHook',0,0);t.call('C3Di_AptEventHook',1,0)
        if k=='withdraw':t.revoked=True
        if k=='backbuffer':t.u.mem_write(nm['gfxCurBuf'],bytes([1-SLOT]))
        if k=='counter':t.w(nm['frameCounter'],0xffffffff)
        if k=='owner':t.w(nm['source_world_id'],3)
        if k=='route':t.w(EE+0x12000,(514+4)*8)
        terminal(t,'PINNED')
        if k!='owner':t.intact()
        else:assert not t.world and not t.sw
    t=create();t.complete();t.missing=True;check(t,'PENDING');t.intact()
    print('PASS 25 invalid proof, identity or lifecycle cases pinned, missing publication receipt held')
    for mutate in [lambda a:setattr(a,'extra',True),lambda a:setattr(a,'revoked',True),
                   lambda a:a.u.mem_write(nm['gspGpuRight'],b'\0'),
                   lambda a:a.u.mem_write(nm['gfxCurBuf'],bytes([1-SLOT])),
                   lambda a:a.tag.__setitem__(1,8)]:
        t=create('geometry');t.complete();t.after=mutate;terminal(t,'PINNED')
        assert not t.sw and t.world==1 and t.key()==0
    t=create('geometry');t.complete()
    t.after=lambda a:a.u.mem_write(nm['gfxFramebufferFormats'],b'\0')
    terminal(t,'PINNED');assert not t.sw and t.world==1
    print('PASS 6 postcommit invalidations pinned without retrying loader, blit or restoring old')
    print('step result counts including duplicate terminal checks',dict(total))
    return total
if __name__=='__main__':
    check_sources()
    # Deliberate misuse must fail at compile time. An enum alone would convert.
    bad=subprocess.run([cc,'-fsyntax-only','-x','c','-'],input='#include "hot_pending.c"\nbool bad(Hot *h){return !hot_step(h);}\n',text=True,capture_output=True)
    assert bad.returncode!=0 and 'wrong type argument to unary exclamation mark' in bad.stderr,bad.stderr
    print('PASS compiler rejected !hot_step(h) as a fallback condition')
    z=Trial(build('-O2',False),'atlas',True).opened()
    z.irq(0);z.irq(5);z.irq(4);z.consumed();z.ack=True;z.irq(2);z.irq(3)
    assert z.step()=='PINNED' and not z.seen
    z.intact()
    print('PASS default adapter unavailable, pinned even after complete sequence')
    assert suite(build('-O2'))==suite(build('-Os'))
    print('PASS both ARM optimization levels')

