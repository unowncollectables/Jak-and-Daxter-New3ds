from owner_arm import *
LO=(0x30120000,0x30160000)
M=230400
IDX.update({b'*master-mode*':8500,b'progress':8510,b'*progress-process*':8520,b'*progress-state*':8530})
def symval(k):return 8*(514+IDX[k])
class Display(Trial):
    def __init__(self,code,fail='atlas',authority=True,panel=False,route='',prompt=True,title=1,frames=120):
        super().__init__(code,fail,authority)
        self.u.mem_map(0x30100000,0x100000)
        self.u.mem_write(LO[0],b'\xaa'*M);self.u.mem_write(LO[1],b'\xbb'*M)
        self.pristine=self.bottom()
        self.u.mem_write(nm['journal_art_ready'],b'\1')
        self.w(EE+0x11000-4,0x13004)
        for off,val in [(92,3),(20,76),(88,4)]:
            self.u.mem_write(EE+0x11000+off,struct.pack('<f',val))
        self.w(EE+symval(b'*master-mode*'),symval(b'progress') if prompt or panel else 0)
        self.panel=panel;self.saw_pending=[]
        if panel:
            self.w(EE+symval(b'*progress-process*'),0x14000)
            self.w(EE+0x14000,0x15000);self.w(EE+0x15000-4,0x13008)
            self.w(EE+0x15000+36,8);self.w(EE+0x15000+124,12)
        self.epoch=7;self.route=route;self.routes=[];self.apt=0;self.bottoms=0;self.tops=0
        self.idle=False;self.inject=None;self.active=False;self.batch=entries[:];self.ngen=GEN
        self.offset=0;self.permit_second=True;self.badcount=False;self.barrier=False
        self.topslots=PHYS;self.raster=False;self.opened_owner=False
        self.hits=[];self.frames=frames;self.title=title
        if route=='release-title':
            self.w(nm['source_world_id'],29);self.w(REQ+12,29)
            self.w(nm['source_title_sky'],X+0x3000)
            uaddr=self.word(0x4c1898)+3408
            self.u.mem_write(uaddr,b'\1')
        for k in ['od_counts','od_startup','aptMainLoop','gk_source_intro_owns_level_boundaries',
            'gk_source_startup_position','gk_call1','gk_source_title_progress_panel','source_render_opening_a',
            'source_render_opening_bc','gk_source_opening_a_position','gk_source_opening_bc_position',
            'gk_source_journal_prompt_active','gk_type_offset','np_draw_owner']:
            self.u.hook_add(UC_HOOK_CODE,self.hook,k,nm[k],nm[k])
        self.u.hook_add(UC_HOOK_CODE,self.hook,'startup-entry',0x4c1430,0x4c1430)
        self.u.hook_add(UC_HOOK_CODE,self.hook,'journal-flush',0x4d19a8,0x4d19a8)
    def irq(self,e,pause=False):
        # A prior non-paused completion may already have translated this
        # block with another stop address. Reset only the host JIT cache.
        if pause:self.u.ctl_flush_tb()
        super().irq(e,pause)
    def bottom(self):return tuple(sha(self.u.mem_read(x,M)) for x in LO)
    def opened(self):
        assert self.call('owner_open',STATE,REQ,self.frames,self.title)==0
        self.opened_owner=True
        return self
    def observe(self,ptr):
        self.seen+=1
        g=self.ngen
        slot=(g-120)%2
        accepted=(self.authority and (g==GEN or self.permit_second))
        # Only a ticket-scoped external oracle may supply EXCLUSIVE and ORDERED.
        # Verify observed SDK data separately. Never infer the oracle from it.
        exact=(self.word(nm['curQueue'])==Q and self.word(Q)==STORE and self.word(Q+12)==nm['onQueueFinish']
           and self.issued[self.offset:]==self.batch and bytes(self.u.mem_read(STORE,96))==b''.join(self.batch)
           and self.fields()[:3]==(32,3,3) and self.fields()[3]<=3 and self.read('isActive')
           and self.events==[0,5,4][:len(self.events)] and not self.extra
           and self.word(nm['boot_target'])==TARGET and not self.read('inSafeTransfer')
           and not self.read('isTopStereo') and not self.read('needSwapBot')
           and self.u.mem_read(nm['gfxFramebufferFormats'],2)==b'\1\1' and self.u.mem_read(nm['gfxIsDoubleBuf'],2)==b'\1\1'
           and self.u.mem_read(nm['gfxTopFramebuffers'],8)==pack(*PHYS)
           and self.u.mem_read(nm['gfxBottomFramebuffers'],8)==pack(*LO)
           and self.word(EE+0x12000)==(514+3)*8
           and all(self.word(nm['gspEventCb']+8+4*i)==nm['onVBlank'+str(i)] for i in (0,1)))
        flags=(1 if exact else 0)|(6 if accepted else 0)|8|32
        if not self.read('inFrame'):flags|=16
        pubs=[v for v in self.published if v[0]==0]
        if (not self.missing and self.done and self.returns==1+g-GEN and self.pause is None
            and len(pubs)==1+g-GEN+self.tops and pubs[g-GEN]==(0,slot,PHYS[slot],PHYS[slot],720,0x141)
            and self.fields()[3]==3 and not self.read('needSwapTop')):flags|=64
        if self.cancel:flags|=128
        self.w(ptr,991,self.epoch,g,TARGET,PHYS[slot],2,Q,flags^self.corrupt,FRAME)
        return int(not self.revoked)
    def hook(self,u,pc,size,k):
        r=lambda i:u.reg_read(UC_ARM_REG_R0+i)
        ptr=r(0);ret=0
        if self.inject:self.inject(self,k)
        if k=='hp_snapshot':ret=self.observe(ptr)
        elif k=='od_counts':
            self.w(ptr,self.tops,self.bottoms+int(self.badcount));ret=1
        elif k=='aptMainLoop':self.apt+=1;return
        elif k=='od_startup':
            self.routes.append('startup')
            if self.route=='startup':self.event='submit';u.emu_stop();return
            self.event='startup';u.emu_stop();return
        elif k in ('startup-entry','journal-flush','np_draw_owner','gk_source_title_progress_panel'):
            self.hits.append(k);return
        elif k=='gk_source_startup_position':
            if self.panel:self.w(ptr,1);self.w(r(1),1);ret=1
        elif k=='gk_call1':
            assert self.panel;ret=1
        elif k in ['source_render_opening_a','source_render_opening_bc','source_render_world']:
            name={'source_render_opening_a':'A','source_render_opening_bc':'BC','source_render_world':'world'}[k]
            self.routes.append(name)
            if self.route==name:
                self.event='submit';u.emu_stop();return
            if name=='world':return super().hook(u,pc,size,k)
            return
        elif k=='gk_source_opening_a_position' and self.route=='missA':
            self.w(ptr,100);ret=1
        elif k=='gk_source_opening_bc_position' and self.route=='missBC':
            self.w(ptr,1);self.w(r(1),100);ret=1
        elif k=='fopen' and self.routes[-1] in ('A','BC'):
            self.hits.append('missing-'+self.routes[-1])
        elif k=='gk_source_intro_owns_level_boundaries' and self.route=='release-title':
            ret=1
        elif k in ('gk_source_intro_owns_level_boundaries','gk_source_opening_a_position','gk_source_opening_bc_position'):pass
        elif k in ('gk_source_journal_prompt_active','gk_source_field_journal'):
            self.routes.append('prompt' if k.endswith('active') else 'journal');return
        elif k=='gk_type_offset':
            typ=bytes(u.mem_read(ptr,32)).split(b'\0')[0]
            ret={b'game-info':0x13004,b'progress':0x13008,b'auto-save':0,b'progress-global-state':0}[typ]
        elif k=='gk_sym_value' and bytes(u.mem_read(ptr,18)).startswith(b'*progress-process*'):
            ret=0x14000 if self.panel else 0
        elif k=='gfxScreenSwapBuffers' and ptr==1:
            self.trace.append('bottom-swap');return
        elif k=='gspPresentBuffer':
            self.saw_pending.append(bool(self.word(GSP+512+64*ptr)&0xff00))
            if ptr==1:self.bottoms+=1
            elif self.raster:self.tops+=1
            return super().hook(u,pc,size,k)
        elif k=='C3D_FrameBegin' and self.active:return
        else:return super().hook(u,pc,size,k)
        u.reg_write(UC_ARM_REG_R0,ret);u.reg_write(UC_ARM_REG_PC,u.reg_read(UC_ARM_REG_LR))
    def startup(self):
        # Original inlined startup dispatch up to the entry to opening A.
        s=0xc50000;u=self.u;u.reg_write(UC_ARM_REG_SP,s)
        u.reg_write(UC_ARM_REG_R10,nm['source_world_id']+248)
        self.w(s+216,int(self.panel));self.w(s+224,0x20000);self.w(s+164,EE)
        self.segment(0x4c1430,0x4c1458)
        if self.event=='sync':
            assert self.route=='release-title' and self.done and self.ack
            ctx=u.context_save();self.irq(2);self.irq(3);u.context_restore(ctx)
            self.segment(0x4d5aa0,0x4c1458)
        assert self.event is None
    def next_submission(self):
        # True route is a substitute for geometry generation. Actual queue
        # acquire, queue entries and callbacks. Only the saved 120->121 pair.
        assert self.ngen==120 and self.done and self.ack
        self.active=True;assert self.call('C3D_FrameBegin',0)==1;self.active=False
        self.ngen+=1;self.events=[];self.done=self.ack=False;self.offset=len(self.issued)
        self.batch=[pack(*(int(i,16) for i in row.split()[7:]))for row in log.decode().splitlines()if ' 121 S ' in row]
        assert len(self.batch)==3 and struct.unpack_from('<I',self.batch[-1],8)[0]==B
        for e in self.batch:
            self.u.mem_write(STORE+4096,e);self.call('gxCmdQueueAdd',Q,STORE+4096)
        self.u.mem_write(nm['inFrame'],b'\0');self.u.mem_write(nm['needSwapTop'],b'\1\1')
        self.call('gxCmdQueueRun',Q)
        assert self.issued[self.offset:]==self.batch
    def segment(self,start,stop):
        self.event=None
        try:self.u.emu_start(start,stop,count=12000000)
        except Exception:
            print('exception',hex(self.u.reg_read(UC_ARM_REG_PC)),self.routes,self.hits,self.trace)
            raise
        assert self.event or self.u.reg_read(UC_ARM_REG_PC)==stop,(hex(self.u.reg_read(UC_ARM_REG_PC)),self.trace)
    def step(self):
        u=self.u
        u.reg_write(UC_ARM_REG_SP,0xc80000);u.reg_write(UC_ARM_REG_R0,STATE);u.reg_write(UC_ARM_REG_LR,END)
        pc=nm['owner_step']
        while True:
            self.segment(pc,END)
            if not self.event:break
            ctx=u.context_save();pc=u.reg_read(UC_ARM_REG_LR);ret=None
            if self.event=='sync':
                assert self.pause is None and self.done
                self.trace.append('stock-sync');self.irq(2);self.irq(3);pc=0x4d5aa0
            elif self.event=='hp_software':
                assert self.state()==3 and self.done and self.ack and not self.read('inFrame')
                self.routes.append('fallback');self.raster=True;self.blit(u.reg_read(UC_ARM_REG_R0));self.raster=False
            elif self.event=='startup':self.startup();ret=0
            elif self.event=='submit':self.next_submission();ret=1
            else:raise AssertionError(self.event)
            u.context_restore(ctx)
            if ret is not None:u.reg_write(UC_ARM_REG_R0,ret)
        return RESULT[u.reg_read(UC_ARM_REG_R0)]

    def stock(self):
        # Matched reference: actual contiguous installed gameLiveLoop decision,
        # incl. startup, authored calls, world, prompt, Journal and fallback.
        # The fixture's world hook expects its own independent entry precheck.
        assert self.ack and self.done
        self.w(STATE+44,3)
        s=0xc50000;u=self.u;u.reg_write(UC_ARM_REG_SP,s)
        u.reg_write(UC_ARM_REG_R10,nm['source_world_id']+248)
        self.w(s+216,int(self.panel));self.w(s+224,0x20000);self.w(s+164,EE)
        self.w(s+80,self.frames);self.w(s+168,self.title);self.w(s+196,FRAME)
        self.segment(0x4c1430,0x4c1f94)
        if self.event=='sync':
            ctx=u.context_save();self.irq(2);self.irq(3);u.context_restore(ctx)
            self.segment(0x4d5aa0,0x4c1f94)
        assert self.event is None and self.u.mem_read(B,N)==BGR
    def buffers(self):return tuple(bytes(self.u.mem_read(p,n))for p,n in [(A,N),(B,N),(LO[0],M),(LO[1],M)])

