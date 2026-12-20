from hot_arm import *
STATE,REQ=0xd11000,0xd11100
EE=0xd20000
FRAME=0xd12000
TARGET=0xc30000
GEN=int(sys.argv[1]) if len(sys.argv)>1 else 120
assert GEN in (120,121)
SLOT=GEN-120
PHYS=(0x30000000,0x3008ca00)
A,B=PHYS[SLOT],PHYS[1-SLOT]
# This test process handles one orientation only. The imported emulator
# reads this shared list at construction. The on-disk log stays untouched.
entries[:]=[pack(*(int(i,16) for i in row.split()[7:])) for row in log.decode().splitlines() if ' %d S '%GEN in row]
assert len(entries)==3 and all(len(e)==32 for e in entries)
assert struct.unpack_from('<I',entries[2],8)[0]==A
pub=[tuple(int(i,16) for i in row.split()[7:12]) for row in log.decode().splitlines() if ' %d P '%GEN in row]
assert pub==[(SLOT,A,A,720,0x141)]
N=400*240*3
RGB=bytes((j*17+(j//1200)*9+(j//3)%13)&255 for j in range(N))
BGR=b''.join(RGB[q:q+3][::-1] for x in range(400)for y in reversed(range(240))for q in [1200*y+3*x])
OLD=b'\xa5'*N;ALT=b'\x6b'*N
RESULT=['PENDING','NATIVE','SOFTWARE','CANCELLED','PINNED','CLOSED','LATE_CANCEL']
EEVAL={b'*target*':0x10000,b'*game-info*':0x11000,b'*math-camera*':0x13000}
IDX={b'play':1,b'active':2,b'village1':3,b'beach':4,b'training':5}
X=0x30300000
class Trial(Arm):
    def __init__(self,code,fail='atlas',authority=False):
        super().__init__()
        u=self.u
        u.mem_map(BASE,0x100000);u.mem_write(BASE,code)
        u.mem_write(nm['gfxCurBuf'],bytes([1-SLOT,1]))
        assert self.call('gfxGetFramebuffer',0,0,0,0)==A
        u.mem_map(PHYS[0],0x100000)
        u.mem_write(A,OLD);u.mem_write(B,ALT)
        self.w(nm['gfxBottomFramebuffers'],0x30120000,0x30160000)
        self.w(nm['gk_ee_base'],EE);self.w(nm['boot_target'],TARGET)
        self.w(EE+0x10000+472,0x12000);self.w(EE+0x11000,(514+1)*8)
        self.w(EE+0x12000,(514+3)*8);self.w(EE+0x12000+16,(514+2)*8)
        self.w(nm['source_world_id'],1);self.w(nm['source_world_frames'],GEN)
        u.mem_write(nm['source_white_ready'],b'\1')
        self.slot(X)
        for j,s in enumerate(['source_training_view_batches','source_training_draw_boxes','source_training_subruns','source_training_pond_basis']):
            self.w(nm[s],X+64+16*j)
        u.mem_write(nm['source_training_cloud_ready'],b'\1')
        self.w(REQ,991,7,GEN,1,2,TARGET,A,B,Q,FRAME,0x40000000)
        self.tag=[991,7,GEN,TARGET,A,2,Q,0,FRAME]
        self.fail=fail;self.authority=authority;self.done=False;self.cancel=False
        self.corrupt=0;self.after=None;self.extra=False;self.revoked=False
        self.trace=[];self.frees=[];self.flush=[];self.world=0;self.sw=0;self.seen=0
        self.event=None;self.ack=False
        self.events=[];self.published=[];self.returns=0;self.missing=False
        hooks=['gk_sym_value','gk_sym_index','source_world_atlas_load','loadRealData','source_visible_camera',
          'gk_logf','snprintf','source_load_heroes','sceneInitFlight','Mtx_PerspTilt','free','linearFree','vramFree',
          'source_render_world','unloadLevel','gs_raster_frame','gspPresentBuffer','GSPGPU_FlushDataCache','hp_snapshot','hp_software',
          'gfxScreenSwapBuffers','C3D_FrameBegin','C3D_FrameEnd','gk_source_field_journal','fopen']
        for k in hooks:
            pc=nm[k];u.hook_add(UC_HOOK_CODE,self.hook,k,pc,pc)
        for pc,k in [(0x4d5a68,'finish-top-return'),(0x4b7664,'clear'),(0x4d5a9c,'sync'),(0x4b77ac,'fail622'),(0x4b8840,'fail626'),
                     (0x4b78fc,'camera_check'),(0x4b74fc,'false'),(0x4c1f94,'stop')]:
            u.hook_add(UC_HOOK_CODE,self.hook,k,pc,pc)
    def irq(self,e,pause=False):
        if e not in (2,3):self.events.append(e)
        super().irq(e,pause)
        if e==4 and not pause:self.done=True
    def resume(self,stop=END):
        super().resume(stop)
        if stop==END:self.done=True
    def slot(self,b):
        self.w(nm['chunks'],b,b+16,b+32);self.w(nm['bundle_tex'],b+48)
        self.w(nm['num_chunks'],1);self.w(nm['tex_count_loaded'],1)
    def key(self):return self.word(nm['source_world_id'])
    def state(self):return self.word(STATE+44)
    def read(self,s):return self.u.mem_read(nm[s],1)[0]
    def hook(self,u,pc,size,k):
        r=lambda i:u.reg_read(UC_ARM_REG_R0+i)
        ptr=r(0);ret=0
        if k=='hp_snapshot':
            self.seen+=1
            obs=self.tag.copy()
            exact=(self.issued==entries and bytes(u.mem_read(STORE,96))==b''.join(entries)
                   and self.word(nm['curQueue'])==Q and self.word(Q)==STORE and self.word(Q+12)==nm['onQueueFinish']
                   and self.fields()[:3]==(32,3,3) and self.fields()[3]<=3 and not self.extra
                   and self.read('gfxFramebufferFormats')==1 and self.read('isActive') and self.read('gfxIsDoubleBuf') and not self.read('inSafeTransfer')
                   and not self.read('isTopStereo') and not self.read('needSwapBot')
                   and self.word(nm['boot_target'])==TARGET and self.word(nm['gfxTopFramebuffers'])==PHYS[0]
                   and self.word(nm['gfxTopFramebuffers']+4)==PHYS[1]
                   and self.word(EE+0x12000)==(514+3)*8)
            flags=(1 if exact else 0)|(6 if self.authority else 0)|8|32
            if not self.read('inFrame'):flags|=16
            if self.events!=[0,5,4][:len(self.events)]:flags&=~1
            if (not self.missing and self.done and self.returns==1 and self.pause is None
                and self.published==[(0,SLOT,A,A,720,0x141)] and self.fields()[3]==3
                and not self.read('needSwapTop')):flags|=64
            if self.cancel:flags|=128
            obs[7]=flags^self.corrupt
            self.w(ptr,*obs)
            ret=int(not self.revoked)
        elif k in ('hp_software','sync','stop'):
            self.event=k;u.emu_stop();return
        elif k in ('C3D_FrameBegin','C3D_FrameEnd','gk_source_field_journal'):
            raise AssertionError('unexpected '+k)
        elif k=='source_render_world':
            self.world+=1;self.trace.append('world')
            assert self.state()==3 and self.done and self.ack and not self.read('inFrame')
            if self.fail=='native':ret=1 # control for the true edge only
            else:return
        elif k in ('unloadLevel','clear','fail622','fail626','camera_check','false'):
            self.trace.append(k)
            return
        elif k in ('gk_sym_value','gk_sym_index'):
            s=bytes(u.mem_read(ptr,30)).split(b'\0')[0]
            ret=(EEVAL if k=='gk_sym_value' else IDX)[s]
        elif k=='source_world_atlas_load':
            self.trace.append('atlas')
            assert bytes(u.mem_read(ptr,32)).split(b'\0')[0]==b'village1-opening.j3dl'
            if self.after:self.after(self)
            if self.fail=='atlas':return # original open will fail
            ret=1
        elif k=='fopen':
            self.trace.append('open-failed')
            assert self.fail=='atlas'
        elif k=='loadRealData':
            self.trace.append('geometry');self.slot(X+0x1000)
            ret=int(self.fail!='geometry')
        elif k=='source_visible_camera':
            assert self.fail=='camera';self.trace.append('bad-camera')
        elif k in ('free','linearFree','vramFree'):
            if ptr:self.frees.append(ptr)
        elif k=='gs_raster_frame':
            assert ptr==FRAME and r(1)==0x86c014 and r(2)==0
            self.trace.append('raster');u.mem_write(r(1),RGB)
        elif k=='GSPGPU_FlushDataCache':
            self.flush.append((ptr,r(1)))
        elif k=='gspPresentBuffer':
            sp=u.reg_read(UC_ARM_REG_SP)
            self.published.append((ptr,r(1),r(2),r(3),self.word(sp),self.word(sp+4)))
            return
        elif k=='finish-top-return':
            self.returns+=1;return
        elif k=='gfxScreenSwapBuffers':
            assert ptr==0 and r(1)==0
            self.trace.append('swap');return
        elif k not in ('snprintf','gk_logf','source_load_heroes','sceneInitFlight','Mtx_PerspTilt'):
            raise AssertionError(k)
        u.reg_write(UC_ARM_REG_R0,ret)
        u.reg_write(UC_ARM_REG_PC,u.reg_read(UC_ARM_REG_LR))
    def segment(self,start,stop):
        self.event=None
        try:self.u.emu_start(start,stop,count=1800000)
        except Exception:
            print(hex(self.u.reg_read(UC_ARM_REG_PC)),self.trace);raise
        assert self.event or self.u.reg_read(UC_ARM_REG_PC)==stop,(hex(self.u.reg_read(UC_ARM_REG_PC)),self.trace)
    def blit(self,frame):
        # Original main.c:11902-05. No service wait at 11906 is entered.
        u=self.u;self.sw+=1
        u.reg_write(UC_ARM_REG_SP,0xc60000)
        self.w(0xc60000+196,frame)
        self.segment(0x4c1ef4,0x4c1f94)
        assert self.event is None
    def step(self):
        u=self.u
        u.reg_write(UC_ARM_REG_SP,0xc80000)
        u.reg_write(UC_ARM_REG_R0,STATE);u.reg_write(UC_ARM_REG_LR,END)
        pc=nm['hot_step']
        while True:
            self.segment(pc,END)
            if not self.event:break
            ctx=u.context_save()
            if self.event=='sync':
                # Original hot FrameSync before unload. Substitute only its
                # wait call with two simulated serial VBlank callbacks.
                assert self.pause is None and self.done
                self.trace.append('stock-sync')
                self.irq(2);self.irq(3);pc=0x4d5aa0
            elif self.event=='hp_software':
                assert self.state()==3 and self.done and self.ack and not self.read('inFrame')
                pc=u.reg_read(UC_ARM_REG_LR)
                self.blit(u.reg_read(UC_ARM_REG_R0))
            else:raise AssertionError(self.event)
            u.context_restore(ctx)
        return RESULT[u.reg_read(UC_ARM_REG_R0)]
    def opened(self):
        assert self.call('hot_open',STATE,REQ)==0
        return self
    def complete(self):
        self.irq(0);self.irq(5);self.irq(4)
        assert self.pending()==(1,0)
        assert self.step()=='PENDING'
        self.consumed();self.ack=True;self.irq(2);self.irq(3)
    def intact(self):
        assert self.world==self.sw==0 and not self.frees and not self.flush and self.key()==1
        assert self.u.mem_read(A,N)==OLD and self.u.mem_read(B,N)==ALT
        assert self.word(nm['source_training_view_batches'])==X+64 and self.read('source_training_cloud_ready')
        assert self.word(nm['num_chunks'])==1 and self.word(nm['tex_count_loaded'])==1
        assert self.issued==entries
if __name__=='__main__':
    code=build('-O2')
    for f in ('atlas','geometry','camera'):
        t=Trial(code,f,True).opened();print(t.step());t.complete()
        print(f,t.step(),t.published,t.trace,t.key(),t.u.mem_read(B,N)==BGR)

