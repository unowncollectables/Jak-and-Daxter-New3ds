"""Private ARM display-owner tests. Run one process per captured generation."""
from owner_fixture import *
assert __debug__
def signature(t):
    return (t.routes[:],t.trace[:],t.hits[:],t.frees[:],t.flush[:],t.published[:],t.bottom(),sha(t.u.mem_read(A,N)),sha(t.u.mem_read(B,N)))
def expect(t,code):
    v=t.step()
    assert v==code,(code,v,t.routes,t.trace,t.hits,t.pending(),t.published,t.events)
    assert not any(t.saw_pending)
    assert not t.read('inFrame')
def held(t,code='PENDING'):
    before=signature(t)
    expect(t,code)
    assert before==signature(t)
def stopped(t):
    held(t,'PINNED')
    t.authority=True;t.cancel=False;t.epoch=7;t.revoked=False;t.extra=False
    held(t,'PINNED')
def finish(t,code):
    held(t,code);held(t,'CLOSED')
def tests(code):
    def new(**kw):return Display(code,**kw).opened()
    # Compare all four CPU buffers and ordered publications with the
    # unchanged 64945 branch using identical synthetic memory and input.
    for label,opts in [('atlas',{}),('geometry',dict(fail='geometry')),('camera',dict(fail='camera')),
       ('title-panel',dict(panel=True)),('no-prompt',dict(prompt=False)),('title-hidden',dict(title=0)),
       ('release-title',dict(route='release-title')),('missing-A',dict(route='missA')),('missing-BC',dict(route='missBC'))]:
        ref=new(**opts);ref.complete();ref.stock()
        t=new(**opts);held(t);t.complete()
        for j in range(5):
            expect(t,'PENDING')
            pending=t.pending()
            assert sum(pending)==1
            held(t)
            if pending[1]:
                assert not t.sw and not t.tops
                if label=='title-panel' and j==0:assert t.routes==['startup']
                t.consumed(1)
            else:
                assert t.sw==1 and t.tops==1
                t.consumed();break
        finish(t,'SOFTWARE')
        assert ref.buffers()==t.buffers() and t.u.mem_read(A,N)==OLD and t.u.mem_read(B,N)==BGR
        assert ref.published==t.published and ref.frees==t.frees and ref.flush==t.flush and ref.hits==t.hits
        assert ref.routes==t.routes[1:-1] and t.world==1
        if label=='release-title':
            assert t.frees.count(X+0x3000)==1 and t.word(nm['source_title_sky'])==0
            assert t.trace.count('unloadLevel')==1 and not t.u.mem_read(t.word(0x4c1898)+3408,1)[0]
        if label.startswith('missing'):assert label in t.hits
        assert sum(ref.saw_pending)==int(label=='title-panel')
        assert t.bottoms==(2 if label=='title-panel' else 0 if label in ('no-prompt','title-hidden') else 1)
        print('MATCH',label,'different bytes 0/1036800','bottom posts',t.bottoms,'same-screen pending posts stock/owner',sum(ref.saw_pending),sum(t.saw_pending))
    # Cache hit: prime linked Journal with the same values on a settled screen,
    # acknowledge that earlier display externally, then begin the new ticket.
    t=new();t.complete()
    t.u.reg_write(UC_ARM_REG_SP,0xc60000);t.u.reg_write(UC_ARM_REG_LR,END)
    t.segment(nm['gk_source_field_journal'],END)
    assert t.bottoms==1 and t.pending()==(0,1)
    t.consumed(1);t.bottoms=0;t.routes.clear()
    cached=t.bottom()
    expect(t,'PENDING')
    assert 'journal' in t.routes and t.bottom()==cached and t.bottoms==0 and t.sw==1
    t.consumed();finish(t,'SOFTWARE')
    print('PASS cached Journal true without swap, software issued once')
    # Every paused stage excludes even the false-return title path.
    t=new(panel=True)
    for e in [2,3,0,5]:
        t.irq(e);held(t)
    t.irq(4,True)
    for pc in [nm['gspPresentBuffer'],0x4d5a68,END]:
        held(t);t.resume(pc)
    for e in [2,3]:t.irq(e);held(t)
    t.intact();assert not t.routes and t.bottom()==t.pristine
    t.consumed();t.ack=True;t.cancel=True;finish(t,'CANCELLED');t.intact()
    t=new(panel=True);t.complete();expect(t,'PENDING')
    t.cancel=True;held(t);t.consumed(1);finish(t,'LATE_CANCEL')
    assert t.routes==['startup'] and not t.world and t.key()==1
    t=new(fail='geometry');t.complete();expect(t,'PENDING')
    t.cancel=True;t.consumed(1);finish(t,'LATE_CANCEL')
    assert not t.sw and t.world==1 and t.key()==0
    print('PASS queue and publication pauses, cancellation before routes, after panel, after failed world plus Journal')
    for kind in ['close','suspend','epoch','rights','park-final','invalidation','pending-panel','pending-journal']:
        t=new(panel=kind=='pending-panel')
        if kind=='close':
            t.w(nm['aptFlags'],512)
        elif kind=='invalidation':
            t.irq(0);t.irq(5);t.irq(4,True)
            t.call('owner_invalidate',STATE);t.resume()
        else:
            t.complete()
            if kind=='suspend':
                t.call('C3Di_AptEventHook',0,0);t.call('C3Di_AptEventHook',1,0)
                assert t.word(nm['curQueue'])==0
            elif kind=='epoch':t.epoch+=1
            elif kind=='rights':t.u.mem_write(nm['gspGpuRight'],b'\0')
            elif kind=='park-final':t.w(nm['aptFlags'],1024)
            else:
                expect(t,'PENDING');assert t.pending()==(0,1)
                t.w(nm['aptFlags'],512)
        stopped(t)
        if kind not in ('pending-panel','pending-journal'):assert not t.routes
        assert t.sw==0
    print('PASS 8 APT/epoch cases, including linked aptMainLoop close, suspend/restore queue reset and parked bottom updates')
    for cause in ['unknown-current','unknown-same-type','DMA','foreign','ticket','reader','no-order','lost-record','bottom-owner','counter','new-queue','changed-target','display-format']:
        t=new()
        if cause=='DMA':
            t.irq(0);t.irq(5);t.irq(6)
        elif cause.startswith('unknown'):
            t.authority=False;t.irq(0);t.irq(5);t.irq(4);t.consumed();t.ack=True;t.irq(2);t.irq(3)
        else:
            t.complete()
            if cause=='foreign':t.extra=True
            if cause=='ticket':t.w(STATE,990)
            if cause=='reader':t.corrupt=32
            if cause=='no-order':t.corrupt=4
            if cause=='lost-record':t.revoked=True
            if cause=='bottom-owner':t.w(nm['gfxBottomFramebuffers'],A)
            if cause=='counter':t.badcount=True
            if cause=='new-queue':t.w(nm['curQueue'],Q+0x100)
            if cause=='changed-target':t.w(nm['boot_target'],TARGET+4)
            if cause=='display-format':t.u.mem_write(nm['gfxFramebufferFormats']+1,b'\0')
        stopped(t);assert not t.routes and t.bottom()==t.pristine and t.sw==0
    t=new();t.complete();t.missing=True;stopped(t);t.missing=False;held(t,'PINNED');assert not t.routes
    t=new(route='release-title');t.complete();t.cancel=True;finish(t,'CANCELLED')
    assert t.key()==29 and t.word(nm['source_title_sky'])==X+0x3000 and not t.frees
    print('PASS 13 invalid inputs pinned, missing finish pinned after post-idle relay progress, no observer can distinguish stale same-type substitution')
    for where,expected in [('gk_source_startup_position',['startup']),('gk_source_opening_a_position',['startup','A']),
         ('gk_source_opening_bc_position',['startup','A','BC']),('source_world_atlas_load',['startup','A','BC','world']),
         ('gk_source_journal_prompt_active',['startup','A','BC','world','prompt'])]:
        t=new();t.complete()
        t.inject=lambda x,k:setattr(x,'extra',True) if k==where else None
        expect(t,'PINNED');held(t,'PINNED');assert t.routes==expected and t.sw==0
    print('PASS contamination at 5 route boundaries blocks every following writer')
    if GEN!=120:return
    routes=['startup','A','BC','world']
    for route in routes:
        t=new(route=route);t.complete();expect(t,'PENDING')
        assert t.routes==routes[:routes.index(route)+1] and t.fields()[-1]==0
        held(t);t.irq(0);t.irq(5);held(t);t.irq(4,True);held(t)
        t.resume();t.irq(2);t.irq(3);held(t)
        assert t.bottom()==t.pristine and not t.bottoms
        t.consumed();t.ack=True
        if route=='world':
            expect(t,'PENDING');assert t.bottoms==1 and t.routes[-2:]==['prompt','journal']
            t.consumed(1)
        finish(t,'NATIVE')
        assert t.sw==0 and len(t.issued)==6 and t.returns==2
        if route!='world':assert not t.bottoms
    for frame in [120,121]:
        t=new(route='world',frames=frame,prompt=False)
        t.complete();expect(t,'PENDING');t.complete()
        if frame==120:
            expect(t,'PENDING');assert t.bottoms==1;t.consumed(1)
        else:assert not t.bottoms
        expect(t,'NATIVE');held(t,'CLOSED');assert ('journal' in t.routes)==(frame==120) and t.routes.count('prompt')==1
    print('PASS 4 simulated true routes with actual linked 120 -> 121 queue handoff, authored short circuit, prompt and eighth-frame cadence')
    for route in routes:
        t=new(route=route);t.permit_second=False;t.complete()
        expect(t,'PINNED');assert not t.bottoms and not t.sw
        t.irq(0);t.irq(5);t.irq(4);t.consumed();t.irq(2);t.irq(3);stopped(t)
    print('PASS unproven successor generation pinned for all four routes, no late reactivation')
if __name__=='__main__':
    print('GEN',GEN,'source',sha(Path('display_owner.c').read_bytes()),'ELF',sha(raw),'trace',sha(log))
    for filename in ('main.c','native-source-world.inc','native-startup-picture.inc','native-source-opening-camera.inc',
        'native-source-opening-bc-camera.inc','native-source-journal.c','native-source-progress-panel.inc'):
        print(filename,sha((base.parent/'jak-64938-fix/orb/source'/filename).read_bytes()))
    z=Display(compile_owner(offline=False)).opened();z.irq(0);z.irq(5);z.irq(4);z.consumed();z.irq(2);z.irq(3)
    stopped(z);assert not z.routes and not z.seen
    print('PASS default adapter denies')
    for opt in ['-O2','-Os']:tests(compile_owner(opt))
    print('PASS display owner',GEN)


