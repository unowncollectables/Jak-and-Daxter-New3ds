"""Interrupt a real owner_step call at its original ARM instruction boundary."""
from native_success_test import *
class Interrupted(Native):
    def arm_cut(self,addr,occurrence=1):
        self.cut=None
        def pause(u,pc,size,user):
            nonlocal occurrence
            occurrence-=1
            if occurrence==0:
                self.event='reenter';self.cut=pc;u.emu_stop()
        self.u.hook_add(UC_HOOK_CODE,pause,None,addr,addr)
        self.u.ctl_flush_tb()
    def run(self,start,end):
        super().run(start,end)
        if self.event!='reenter':return
        u=self.u;ctx=u.context_save();pc=u.reg_read(UC_ARM_REG_PC)
        assert pc==self.cut
        def nested(name):
            u.reg_write(UC_ARM_REG_SP,0xc88000)
            u.reg_write(UC_ARM_REG_LR,END);u.reg_write(UC_ARM_REG_R0,STATE)
            super(Interrupted,self).run(nm[name],END)
            assert self.event is None
            return u.reg_read(UC_ARM_REG_R0)
        self.at=(self.read('inFrame'),len(self.ring_results),self.key(),self.fields()[-1])
        before=self.routes[:],self.apt,self.frees[:],self.issued[:],self.bottom()
        assert RESULT[nested('owner_step')]=='PENDING'
        assert before==(self.routes,self.apt,self.frees,self.issued,self.bottom())
        nested('owner_invalidate')
        # The same already-admitted render function is still on the stack.
        # Resume it unmodified. Do not synthesize a return or close a frame.
        u.context_restore(ctx);super().run(pc,end)
        if self.which=='startup':assert self.event=='auth-done' and end==0x4c1458
        else:assert self.event is None
def assert_locked(t):
    assert not t.sw and not t.bottoms and t.bottom()==t.pristine
    assert len(t.issued)==6 and t.trace.count('unloadLevel')==1 and not t.read('inFrame')
    assert t.u.mem_read(A,N)==OLD and t.u.mem_read(B,N)==ALT
    stop(t)
    t.epoch=7;t.authority=True;t.permit_second=True;t.extra=False;t.missing=False
    stop(t)
def late(t):
    # Synthetic type-correct notifications even for a deliberately failed
    # submission. This negative control is not evidence of real hardware events.
    frozen=t.routes[:],t.frees[:],t.issued[:],t.bottom()
    for e in [0,5,4]:t.irq(e)
    assert t.pending()==(1,0) and t.returns==2
    t.consumed();t.irq(2);t.irq(3)
    assert_locked(t)
    assert frozen==(t.routes,t.frees,t.issued,t.bottom())
def init(c):
    t=Interrupted(c,'world').opened();t.complete();t.stage='new'
    return t
if __name__=='__main__':
    c=compile_owner()
    print('source',sha(Path('native_submit.py').read_bytes()),'GEN',GEN,'installed',sha(raw))
    legacy=(0x30120000,0x30160000)
    assert not layout_ok(legacy) and layout_ok(LO)
    t=init(c);t.w(nm['gfxBottomFramebuffers'],*legacy)
    stop(t)
    assert not t.routes and not t.frees
    print('PASS overlapping layout blocked before admission, corrected buffers',list(map(hex,LO)))
    t=Native(c,'world',authority=False).opened()
    for e in [0,5,4]:t.irq(e)
    t.consumed();t.irq(2);t.irq(3);stop(t)
    t.intact();assert not t.routes
    print('PASS unknown predecessor pinned before all renderers and frees')
    for cut in (False,True):
        t=init(c);t.denied.add('village1-opening.j3dl')
        if cut:t.arm_cut(0x4b77ac)
        result=t.step()
        assert 'fail622' in t.trace and t.issued==entries and not t.ring_results and not t.draws
        if cut:
            assert t.cut and result=='PINNED' and t.bottom()==t.pristine and not t.sw and not t.bottoms
            stop(t)
        else:
            assert result=='PENDING' and t.pending()==(0,1) and not t.sw
            stop(t,'PENDING');t.consumed(1)
            assert t.step()=='PENDING' and t.pending()==(1,0) and t.sw==1
            stop(t,'PENDING');t.consumed();stop(t,'SOFTWARE');stop(t,'CLOSED')
            assert t.u.mem_read(B,N)==BGR and t.u.mem_read(A,N)==OLD
        print('PASS real atlas open failure, invalidated',cut,'bottom posts',t.bottoms,'fallback',t.sw)
    for which,site in [('startup',0x4c3210),('A',0x4be664),('D2',0x4bf974)]:
        t=Interrupted(c,which).opened();t.complete();t.stage='new';t.arm_cut(site)
        assert t.step()=='PINNED' and t.cut and not validate(t)
        assert_locked(t);late(t)
        print('PASS',which,'interrupted before FrameEnd, producer continued, owner pinned')
    for label,site,n in [('before-first-clear',0x4b767c,1),('before-unload',0x4b86d4,1),('inside-Begin-return',0x4b7a8c,1),('before-draw',0x4b7c24,1),('before-End',0x4b7d0c,1),
                        ('after-clear',0x4d9218,1),('after-list',0x4d9218,2),('after-transfer',0x4d9218,3)]:
        t=init(c);t.arm_cut(site,n)
        result=t.step()
        assert t.cut==site and result=='PINNED' and t.ring_results==[0,0,0],(label,result,t.ring_results)
        assert_locked(t);late(t)
        print('PASS reentry/invalidate',label,hex(site),'at(open,issues,id,last)',t.at,'continued issues',3-t.at[1],'SDK published after late IRQs','owner stayed PINNED')
    for reason in ['cache','kick','ring-full']:
        t=init(c);t.fault=reason
        result=t.step()
        assert result=='PINNED' and t.errors,(reason,result,t.errors)
        assert t.fields()==(32,3,3,0)
        if reason=='cache':assert t.bad_flush and t.errors==['cache']
        if reason=='kick':assert t.ring_results==[0xffffffff,0,0]
        if reason=='ring-full':assert t.ring_results==[0,0xfffffffe,0xfffffffe]
        assert_locked(t)
        late(t)
        print('PASS failed',reason,'returns',[hex(x) for x in t.ring_results],'errors',t.errors,'late notifications unable to reopen owner')
    for reason in ['park','right','reset','epoch','late-work','no-finish','stale-same-type','foreign-DMA','changed-list','pending-bottom']:
        t=init(c)
        assert t.step()=='PENDING'
        if reason=='park':t.w(nm['aptFlags'],512)
        if reason=='right':t.u.mem_write(nm['gspGpuRight'],b'\0')
        if reason=='epoch':t.epoch+=1
        if reason=='late-work':t.extra=True
        if reason=='changed-list':t.w(CMDS,t.word(CMDS)^1)
        if reason=='foreign-DMA':t.irq(0);t.irq(5);t.irq(6)
        if reason in ('reset','no-finish','stale-same-type','pending-bottom'):
            t.irq(0);t.irq(5);t.irq(4,True);stop(t,'PENDING');t.resume()
            t.consumed();t.ack=True;t.irq(2);t.irq(3)
        if reason=='reset':
            t.call('C3Di_AptEventHook',0,0);t.call('C3Di_AptEventHook',1,0)
        if reason=='no-finish':t.missing=True
        if reason=='stale-same-type':t.permit_second=False
        if reason=='pending-bottom':
            t.w(GSP+576,0x101);stop(t,'PENDING')
            t.call('owner_invalidate',STATE)
        assert_locked(t)
        print('PASS',reason,'pinned, no fallback or Journal')
    for which in ['startup','A','B','world']:
        t=start(c,which);t.permit_second=False
        assert t.step()=='PINNED' and t.ring_results==[0,0,0] and t.draws
        late(t)
        print('PASS',which,'unproven issuer pinned even with accepted descriptors and later completion')
    t=init(c);t.cancel=True;stop(t,'CANCELLED');t.intact()
    t=init(c);t.fault=('cancel','return2')
    assert t.step()=='PENDING' and not t.sw
    t.complete();stop(t,'LATE_CANCEL');stop(t,'CLOSED')
    assert not t.bottoms and len(t.issued)==6 and not t.sw
    print('PASS cancel before admission retains old, cancel after issue two drained successor before late cancel, no duplicate presenter')
    print('PASS interrupted native tests')


