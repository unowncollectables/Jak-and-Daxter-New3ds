"""One process per virtual orientation. All callback stimuli are offline."""
from native_interrupt_test import *
from lifecycle_arm import link_life
assert __debug__
RESULT.extend(['GRANTED','QUIET'])
COOKIE=STATE+0x200
DRIVE,CALL,STOP,DEAD,EXEC,REVOKE=1,2,4,8,16,32
class Life(Interrupted):
    def __init__(self,code,which='world',*,authority=False):
        super().__init__(code,which,authority=authority)
        self.permit_second=False
        self.sim=[];self.notices=[];self.hit=None
        for name in ['aptSendCommand','LightEvent_Wait','owner_apt','C3Di_AptEventHook']:
            self.u.hook_add(UC_HOOK_CODE,self.service,name,nm[name],nm[name])
        # Real aptHook prepends to the existing linked C3D_Init cookie chain.
        first=nm['aptFirstHook']
        prior=self.u.mem_read(first,12)
        assert self.word(first+4)==nm['C3Di_AptEventHook']
        self.call('aptHook',COOKIE,nm['owner_apt'],STATE)
        assert self.u.mem_read(COOKIE,12)==prior and self.u.mem_read(first,12)==pack(COOKIE,nm['owner_apt'],STATE)
        self.opened()
    def service(self,u,pc,size,name):
        arg=u.reg_read(UC_ARM_REG_R0)
        if name in ('owner_apt','C3Di_AptEventHook'):
            self.notices.append((name,arg));return
        if name=='aptSendCommand':
            assert self.word(arg)==0x3f0040 and u.reg_read(UC_ARM_REG_LR)==0x4dc574
        else:
            assert arg==nm['aptSleepEvent'] and u.reg_read(UC_ARM_REG_LR)==0x4dc57c
        self.sim.append(name);self.ret()
    def life(self):return self.word(STATE+92)
    def held(self):return self.word(STATE+96)
    def cut_at(self,pc,n=1,how='hard'):
        self.how=how;self.arm_cut(pc,n)
    def signature(self):
        return (tuple(self.routes),tuple(self.frees),tuple(self.issued),self.bottom(),self.sw,self.bottoms,
                tuple(self.published),self.apt,self.key(),self.read('inFrame'),self.fields(),self.held())
    def run(self,start,end):
        Native.run(self,start,end)
        if self.event!='reenter':return
        u=self.u;pc=u.reg_read(UC_ARM_REG_PC);ctx=u.context_save()
        assert pc==self.cut and self.hit is None
        def nested(name,*args):
            u.reg_write(UC_ARM_REG_SP,0xc88000);u.reg_write(UC_ARM_REG_LR,END)
            for i,v in enumerate(args):u.reg_write(UC_ARM_REG_R0+i,v)
            Native.run(self,nm[name],END)
            assert self.event is None
            return u.reg_read(UC_ARM_REG_R0)
        self.hit=(pc,self.life(),self.held(),len(self.ring_results),self.read('inFrame'))
        before=self.signature()
        assert RESULT[nested('owner_step',STATE)]=='PENDING'
        if self.how in ('soft','both'):nested('owner_stop',STATE)
        if self.how in ('hard','both'):
            nested('owner_apt',0,STATE)
            nested('owner_apt',1,STATE)
        self.after_signal=self.life()
        prior=self.hit[1]
        assert self.after_signal==(prior | (STOP if self.how!='hard' else 0) |
               ((REVOKE if prior&EXEC else DEAD) if self.how!='soft' else 0))
        expect='PENDING' if self.how=='soft' else 'PINNED'
        assert RESULT[nested('owner_step',STATE)]==expect
        assert self.signature()==before and self.life()&DRIVE
        u.context_restore(ctx);Native.run(self,pc,end)
        assert self.event is None or (self.event=='auth-done' and end==0x4c1458)
def ready(c,which='world',permit=True):
    t=Life(c,which,authority=True)
    assert t.step()=='PENDING' and not t.routes
    t.complete();t.stage='new';t.permit_second=permit
    return t
def locked(t):
    assert t.life()&DEAD and not t.life()&(CALL|DRIVE|EXEC|REVOKE),t.life()
    before=t.signature()
    t.permit_second=t.authority=True;t.epoch=7;t.extra=t.missing=False
    t.call('owner_stop',STATE);t.call('owner_apt',3,STATE)
    stop(t);stop(t)
    assert t.signature()==before
def old_blocked(t):
    locked(t);t.intact();assert t.bottom()==t.pristine and not t.bottoms
def settle(t):
    assert t.held() and t.life()==STOP and not t.bottoms
    mark=t.routes[:],t.frees[:],t.issued[:],t.bottom()
    for e in (0,5):
        t.irq(e);stop(t,'PENDING')
    t.irq(4,True)
    for pc in (nm['gspPresentBuffer'],0x4d5a68,END):
        stop(t,'PENDING');t.resume(pc)
    assert t.returns==2 and t.pending()==(1,0)
    for e in (2,3):
        t.irq(e);stop(t,'PENDING')
    assert t.held()
    t.consumed();t.ack=True
    stop(t,'QUIET');stop(t,'CLOSED')
    assert t.life()==STOP and not t.held() and not t.bottoms and not t.sw
    assert mark==(t.routes,t.frees,t.issued,t.bottom())
def interrupted(t):
    assert t.step()=='PINNED' and t.hit and t.held()
    assert_locked(t);late(t);locked(t)
def boundaries(c):
    assert c[nm['claim']-BASE+24:nm['claim']-BASE+28]==pack(0xe1801f93)
    for label,addr in [('preclaim',nm['claim']),('pre-STREX',nm['claim']+24),('post-STREX',nm['claim']+28),('recheck',nm['admitted']),('branch',0xd0095c),('entry',nm['renderer_entry']),('entry-STREX',0xd00140)]:
        for how in ('hard','soft'):
            t=ready(c);t.cut_at(addr,4,how)
            assert t.step()==('PINNED' if how=='hard' else 'PENDING'),(label,t.hit,t.routes,t.life())
            assert t.hit and t.hit[1]==(1 if label in ('preclaim','pre-STREX') else 3),t.hit
            assert t.routes==['startup','A','BC'] and not t.held()
            if how=='hard':old_blocked(t)
            else:
                stop(t,'QUIET');stop(t,'CLOSED');t.intact()
            print('PASS claim',label,how,hex(addr),'lifecycle at cut',t.hit[1],'world excluded')
    for idx,name in enumerate(['startup','A','BC','world','prompt','journal','fallback'],1):
        t=ready(c);t.denied.add('village1-opening.j3dl')
        if idx==7:
            assert t.step()=='PENDING' and t.pending()==(0,1);t.consumed(1)
        t.cut_at(0xd00140,1 if idx==7 else idx)
        assert t.step()=='PINNED' and t.hit and name not in t.routes,(name,t.routes,t.hit)
        assert not t.sw and t.issued==entries and t.bottoms==int(idx==7)
        locked(t)
        print('PASS excluded',name,'earlier routes',t.routes)
def lifecycle(c):
    for submitted in (False,True):
        t=ready(c)
        if submitted:assert t.step()=='PENDING'
        t.w(nm['aptFlags'],8)
        assert t.step()=='PINNED'
        assert t.notices==[(k,e) for e in (2,3) for k in ('owner_apt','C3Di_AptEventHook')]
        assert t.sim==['aptSendCommand','LightEvent_Wait'] and not (t.word(nm['aptFlags'])&10)
        order=t.notices[:]
        if submitted:late(t);locked(t)
        else:old_blocked(t)
        print('PASS real sleep/wake chain','in-flight' if submitted else 'prior-settled',order)
    for e in [0,1,2,3,4,99]:
        t=ready(c);t.call('owner_apt',e,STATE)
        old_blocked(t)
    print('PASS single hard notices 0..4 + unknown all irreversible')
    for flag in [512,1024]:
        t=ready(c);t.w(nm['aptFlags'],flag);stop(t);old_blocked(t)
    print('PASS aptMainLoop false 0x200/0x400')
    t=ready(c);t.call('owner_apt',0,STATE);t.call('C3Di_AptEventHook',0,0)
    assert t.fields()==(32,0,0,0),t.fields()
    t.call('owner_apt',1,STATE);t.call('C3Di_AptEventHook',1,0);old_blocked(t)
    print('PASS direct idle suspend and restore with linked C3D queue clear')
def flight(c):
    # Pinned offsets are checked by the controller hash in main.
    for name,pc,n in [('entry-won',0xd00144,4),('stock-world-bl',0xd00234,1),('clear-source',0x4b767c,1),
        ('open-frame',0x4b7a8c,1),('end',0x4b7d0c,1),('fill-return',0x4d9218,1),
        ('list-return',0x4d9218,2),('transfer-return',0x4d9218,3),('body-return',0xd00238,1),('leave-pre-STREX',0xd009c4,4),('leave-post-STREX',0xd009c8,4)]:
        for how in ('soft','hard'):
            t=ready(c);t.cut_at(pc,n,how)
            if how=='hard':
                interrupted(t)
                assert t.after_signal==((DRIVE|DEAD) if pc==0xd009c8 else (DRIVE|CALL|EXEC|REVOKE))
            else:
                assert t.step()=='PENDING'
                check(t);settle(t)
            assert t.hit[1]==(1 if pc==0xd009c8 else 19) and len(t.ring_results)==3 and not validate(t)
            print('PASS',name,how,hex(pc),'before/after signal',t.hit[1],t.after_signal,'issues then',t.hit[3],'final','PINNED' if how=='hard' else 'QUIET')
    t=ready(c);t.cut_at(0x4d9218,2,'both');interrupted(t)
    print('PASS stop plus suspend/restore during list issue, hard wins')
    for which,pc in [('startup',0x4c3210),('A',0x4be664),('D2',0x4bf974)]:
        t=ready(c,which);t.cut_at(pc);interrupted(t)
        assert not validate(t) and t.hit[1]==19
        print('PASS authored',which,'hard at End, pinned')
def uncertain(c):
    t=Life(c);t.call('owner_stop',STATE);stop(t);old_blocked(t)
    t=Life(c,authority=True);t.call('owner_stop',STATE)
    stop(t,'PENDING');t.complete();stop(t,'QUIET');t.intact()
    print('PASS predecessor stop, default denied or externally authorized and drained')
    for why in ['unknown','cache','kick','ring-full','changed','rights','epoch','extra','stale','missing-finish','revoke-paused']:
        t=ready(c,permit=why!='unknown');t.cut_at(0x4d9218,1,'soft')
        if why in ('cache','kick','ring-full'):t.fault=why
        result=t.step()
        if why in ('unknown','cache','kick','ring-full'):
            assert result=='PINNED' and t.hit
            if why!='unknown':assert t.errors
            late(t)
        else:
            assert result=='PENDING'
            if why=='changed':t.w(CMDS,t.word(CMDS)^1)
            if why=='rights':t.u.mem_write(nm['gspGpuRight'],b'\0')
            if why=='epoch':t.epoch+=1
            if why=='extra':t.extra=True
            if why in ('stale','missing-finish','revoke-paused'):
                t.irq(0);t.irq(5);t.irq(4,True);stop(t,'PENDING')
                if why=='revoke-paused':
                    t.call('owner_apt',0,STATE);stop(t)
                t.resume();t.consumed();t.ack=True;t.irq(2);t.irq(3)
                if why=='missing-finish':t.missing=True
                if why=='stale':t.permit_second=False
            stop(t)
        locked(t)
        assert t.held() and not t.sw and not t.bottoms
        print('PASS stop plus',why,'PINNED')
def cpu(c):
    for name,pc,bottom in [('journal-return',0xd002a8,1),('software-return',0xd00190,0)]:
        for how in ('hard','soft'):
            t=ready(c);t.denied.add('village1-opening.j3dl')
            if not bottom:
                assert t.step()=='PENDING' and t.pending()==(0,1);t.consumed(1)
            t.cut_at(pc,1,how)
            expected='PINNED' if how=='hard' else 'PENDING'
            assert t.step()==expected and t.hit and t.hit[1]==19
            assert t.pending()==(1-bottom,bottom) and t.held()
            stop(t,expected);t.consumed(bottom)
            if how=='hard':locked(t)
            else:stop(t,'QUIET');stop(t,'CLOSED')
            assert t.bottoms==1 and t.sw==1-bottom and t.issued==entries
            print('PASS',name,how,'pending acknowledged once, no second writer')
    for where in ('failure','bottom','top'):
        for how in ('hard','soft'):
            t=ready(c);t.denied.add('village1-opening.j3dl')
            if where=='failure':
                t.cut_at(0x4b77ac,1,how)
                assert t.step()==('PINNED' if how=='hard' else 'QUIET')
                assert t.hit and not t.sw and not t.bottoms
            else:
                assert t.step()=='PENDING' and t.bottoms==1 and t.pending()==(0,1)
                if where=='top':
                    t.consumed(1);assert t.step()=='PENDING' and t.sw==1 and t.pending()==(1,0)
                t.call('owner_stop' if how=='soft' else 'owner_invalidate',STATE)
                stop(t,'PENDING' if how=='soft' else 'PINNED')
                t.consumed(int(where=='bottom'))
                stop(t,'QUIET' if how=='soft' else 'PINNED')
                assert t.sw==int(where=='top')
            if how=='hard':locked(t)
            else:stop(t,'CLOSED')
            assert t.issued==entries
            print('PASS failed-load',where,how,'bottom',t.bottoms,'blit',t.sw)
    t=ready(c);t.denied.add('village1-opening.j3dl')
    assert t.step()=='PENDING';t.consumed(1)
    assert t.step()=='PENDING';t.consumed()
    stop(t,'SOFTWARE');stop(t,'CLOSED')
    assert t.sw==t.bottoms==1 and t.u.mem_read(B,N)==BGR and t.u.mem_read(A,N)==OLD
    print('PASS authorized failure retained Journal and software')
def normal(c):
    for name in ['world','startup','A','D2','B','C']:
        t=ready(c,name)
        assert t.step()=='PENDING'
        check(t);finish(t)
        assert t.life()==0 and not t.held()
        known=Path('native-%d.txt'%GEN).read_text().split('PASS '+name+' stage ')[1].splitlines()[1].split()
        assert known[2]==sha(t.command)
        print('PASS original command digest',name,len(t.draws),len(t.command),t.bottoms)
if __name__=='__main__':
    print('orientation',GEN,'installed',sha(raw),'controller',sha(Path('lifecycle_owner.c').read_bytes()))
    t=Life(link_life(offline=False),authority=True)
    stop(t);old_blocked(t)
    print('PASS absent adapter never enters')
    c=link_life()
    assert sha(c)=='1bf9870d89b587604727abe7adcd9a211da5ccbfd46441e4065b44ad77ebffc3'
    boundaries(c);lifecycle(c);flight(c);uncertain(c);cpu(c);normal(c)
    print('PASS lifecycle suite')
