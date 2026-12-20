"""Private, in-memory linked 64945 route -> draw -> FrameEnd -> GX ring.
Only the PREDECESSOR is seeded by retire_sdk. No generated game binary."""
from owner_fixture import *
import owner_fixture as owner_module, hot_fixture as trial_module
import functools
ARCHIVE=base.parent/'jak-64938-fix/exact-replay-64945/user/sdmc/jak3ds'
ALLOW=set('''BEA.DGO fuel-cell-lod0.j3dm fuel-cell-lod0.j3da fuel-cell-lod0.j3dl
game-merc.j3dm eichar-training.j3da sidekick-training.j3da eichar.j3dl sidekick.j3dl
sihis-b-camera.j3ca sihis-c-camera.j3ca misty-intro-bc.j3dl misty-intro-c-memory-fit.j3dl
opening-b-0.j3op opening-c-0.j3op misty-native-opening-clouds.j3sk misty-native-opening-sky.j3sk
village1-opening.j3dl saisa-camera.j3ca sage-intro.j3dm sage.j3dl sage-live-a-0.j3da
saisd2-camera.j3ca sentinel-beach-live.j3dl logo-intro-startup-camera.j3tc title-village1-water.j3dl
title-village1-waves.j3tw logo-startup.j3dm logo-startup.j3dl logo-black-startup.j3dm logo-black-startup.j3dl
logo-live-logo-intro-0.j3da logo-black-live-logo-intro-0.j3da'''.split())
ALLOW.update(a+'-opening-bc.'+ext for a in ['bonelurker','evilbro','evilsis','sidekick-human','darkecocan'] for ext in ('j3dl','j3dm'))
@functools.lru_cache(None)
def asset(key):
    assert key in ALLOW
    path=ARCHIVE/key
    assert path.resolve().parent==ARCHIVE.resolve() and not path.is_symlink()
    return path.read_bytes()
CMDS=0x30189c00
# The descriptor-only fixture spaced its bottom surfaces too far apart
# to coexist with a populated 4 MiB list. Use a packed virtual layout.
LO=owner_module.LO=(CMDS-2*M,CMDS-M)
# Reserve a distinct page range for the old scene's sentinel references.
X=trial_module.X=owner_module.X=0x331f0000
def layout_ok(bottom):
    regions=sorted([(p,p+2*N) for p in PHYS]+[(p,p+M) for p in bottom]+[(CMDS,CMDS+0x400000),(X,X+0x10000)])
    return all(a[1]<=b[0] for a,b in zip(regions,regions[1:]))
TLS=0xc70000
RING=GSP+0x800
PHASES=['C3D_FrameBegin','C3D_FrameBufClear','C3D_FrameDrawOn','sceneRender','C3D_FrameEnd','GX_ProcessCommandList','GX_DisplayTransfer','gxCmdQueueRun']
class Native(Display):
    def __init__(self,code,which='A',authority=True,**kw):
        self.which=which;self.ops=[];self.errors=[];self.times=[];self.fs={};self.assets=[]
        self.callbacks=[];self.messages=[];self.heap=0x1000000;self.lin=CMDS;self.allocated={}
        self.callers=[];self.draws=[];self.ring_results=[];self.kicks=[];self.watch=None
        self.mark=[];self.denied=set();self.fault=None;self.bad_flush=False
        self.command=None;self.stage='seed'
        super().__init__(code,route='',authority=authority,**kw)
        assert self.word(nm['boot_target'])==TARGET and self.word(TARGET+8)==0x1f000000 and self.word(TARGET+12)==0x1f300000
        self.w(nm['gfxBottomFramebuffers'],*LO)
        assert layout_ok(LO) and self.word(Q+20)==CMDS and self.word(Q+24)==0x100000
        assert self.issued==entries and self.word(RING)==0x300
        # Fixture GSP processed the PREVIOUS ring descriptors. Relay remains outstanding.
        self.w(RING,3)
        self.u.mem_write(nm['source_white_ready'],b'\0')
        self.w(EE+0x10000+108,0x16000)
        self.u.mem_write(EE+0x16000+28,struct.pack('<4f',0,0,0,1))
        self.w(EE+0x10000+204,0x18000);self.w(EE+0x18000,0x18100);self.w(EE+0x18100-4,0x9900)
        self.u.mem_write(EE+0x16000+12,struct.pack('<3f',0,4*4096,-5*4096))
        self.u.mem_write(EE+0x13000+844,struct.pack('<3f',0,5*4096,0))
        self.u.mem_write(EE+0x13000+0x20c,struct.pack('<3f',0,0,-1))
        self.stage='old';self.w(nm['cfg_repeat'],1)
        self.w(REQ+40,struct.unpack('<I',struct.pack('<f',self.frames/60))[0])
    def observe(self,ptr):
        if not layout_ok(struct.unpack('<2I',self.u.mem_read(nm['gfxBottomFramebuffers'],8))):
            self.extra=True
        if self.ngen!=GEN:
            self.errors=validate(self)
            if self.errors:self.extra=True
        return super().observe(ptr)
    def next_submission(self):raise AssertionError('old injection forbidden')
    def call(self,name,*args,**kw):
        if name!='C3Di_RenderQueueInit':return super().call(name,*args,**kw)
        u=self.u
        u.mem_map(0x1000000,0x1800000);u.mem_map(0x30200000,0x3000000)
        u.mem_map(0x1f000000,0x600000)
        u.reg_write(UC_ARM_REG_C13_C0_3,TLS)
        self.w(nm['gspGpuHandle'],0xaaaa)
        self.w(nm['__ctru_linear_heap'],0x30000000);self.w(nm['__ctru_linear_heap_size'],0x3200000)
        self.w(Q+32,0)
        for k in ['malloc','calloc','linearAlloc','linearMemAlign','vramAlloc','vramAllocAt','svcSendSyncRequest','memcpy','memset','fread','fseek','ftell','fclose','fgetc','logLine','loadProgress','gk_cinema_voice_loading_yield','linearSpaceFree','gk_source_opening_picture_submitted','gk_source_startup_audio_frame_submitted','C3D_DrawElements','C3D_DrawArrays','C3D_FrameBufClear','C3D_FrameDrawOn','sceneRender','GX_ProcessCommandList','GX_DisplayTransfer','GX_MemoryFill','gxCmdQueueRun','gxCmdQueueAdd','C3D_FrameBufTransfer','C3Di_SplitFrame','shaderProgramConfigure','C3D_TexBind','loadMercFor','loadAnimFor','source_power_cell_load_mode']:
            u.hook_add(UC_HOOK_CODE,self.hook,k,nm[k],nm[k])
        for pc,k in [(0x4d9214,'gx-return'),(0x4d5d1c,'sync'),(0x4c1478,'auth-done'),(0x4c1480,'auth-done'),(0x4c1ed8,'world-done')]:
            u.hook_add(UC_HOOK_CODE,self.hook,k,pc,pc)
        assert super().call('C3D_Init',0x400000)==1 and self.word(Q)==STORE
        # Actual inlined normal shader init through attribute loaders and target.
        u.reg_write(UC_ARM_REG_R10,nm['boot_target']+3996)
        u.reg_write(UC_ARM_REG_R11,nm['uLoc_projection']-280)
        u.reg_write(UC_ARM_REG_R6,1);u.reg_write(UC_ARM_REG_SP,0xc40000)
        self.stage='init';self.segment(0x4cb854,0x4cb94c);assert self.event is None
        self.stage='seed'
        assert self.word(nm['boot_target'])==TARGET and self.word(nm['program'])
        assert self.word(nm['uLoc_projection'])!=self.word(nm['uLoc_modelView'])
        return 0
    def stub(self,u,pc,size,name):
        if name=='gspSubmitGxCommand':
            d=bytes(u.mem_read(u.reg_read(UC_ARM_REG_R0),32))
            self.issued.append(d)
            if self.stage!='seed':
                if self.fault=='ring-full' and len(self.issued)==5:
                    # Forced SDK saturation just before submission two.
                    self.w(RING,0xf03)
                self.ops.append(('submit',u.reg_read(UC_ARM_REG_LR)))
                self.trigger('issue'+str(len(self.issued)-3))
            return # execute actual linked ring instructions
        return super().stub(u,pc,size,name)
    def trigger(self,k):
        if self.watch:self.watch(self,k)
        if self.fault==('cancel',k):self.cancel=True
    def ret(self,x=0):
        self.u.reg_write(UC_ARM_REG_R0,x&0xffffffff)
        self.u.reg_write(UC_ARM_REG_PC,self.u.reg_read(UC_ARM_REG_LR))
    def st(self,p):return bytes(self.u.mem_read(p,320)).split(b'\0')[0].decode('ascii')
    def alloc(self,k,n,align=16):
        if k=='malloc' and self.u.reg_read(UC_ARM_REG_LR)==0x4d430c:return STORE
        if k in ('malloc','calloc') and self.u.reg_read(UC_ARM_REG_LR) in (0x4d604c,0x4d60e0):return TARGET
        field='lin' if k.startswith('linear') else 'heap'
        a=(getattr(self,field)+align-1)&-align
        assert 0<n<0x1600000 and a+n<(X if field=='lin' else 0x2800000),(k,n,a)
        setattr(self,field,a+n);self.allocated[a]=n
        return a
    def fmt(self,dst,size,fmt):
        text=self.st(fmt);args=[self.u.reg_read(UC_ARM_REG_R3)]+[self.word(self.u.reg_read(UC_ARM_REG_SP)+4*i) for i in range(8)]
        def sub(m):
            v=args.pop(0);q=m[0].replace('l','')
            return self.st(v) if q=='%s' else q%v
        s=re.sub(r'%[0-9]*l?[sudxX]',sub,text)
        b=s.encode();self.u.mem_write(dst,b[:size-1]+b'\0')
        return len(b)
    def hook(self,u,pc,size,k):
        r=lambda i:u.reg_read(UC_ARM_REG_R0+i)
        p,b,c,d=[r(i)for i in range(4)];lr=u.reg_read(UC_ARM_REG_LR)
        if k=='svcSendSyncRequest':
            if p==0xaaaa and self.word(TLS+128)==0x80082:
                self.flush.append((self.word(TLS+132),self.word(TLS+136)))
                failed=(self.fault=='cache' and self.word(TLS+132)==0x30000000)
                self.bad_flush |= failed
                self.w(TLS+132,0xffffffff if failed else 0);return self.ret()
            assert p==0xaaaa and self.word(TLS+128)==0xc0000,(hex(p),hex(self.word(TLS+128)),hex(lr))
            self.kicks.append(self.stage)
            fail=self.stage=='new' and self.fault=='kick'
            self.w(TLS+132,0xffffffff if fail else 0);return self.ret()
        if k=='gx-return':
            if self.stage!='seed':self.ring_results.append(p);self.trigger('return'+str(len(self.ring_results)))
            return
        if k in ('malloc','calloc','linearAlloc','linearMemAlign'):
            return self.ret(self.alloc(k,p*b if k=='calloc' else p,b if k=='linearMemAlign' else 128))
        if k in ('vramAlloc','vramAllocAt'):
            assert p==384000
            return self.ret(0x1f000000 if k=='vramAlloc' else 0x1f300000)
        if k=='linearSpaceFree':return self.ret(X-self.lin)
        if k in ('memcpy','memset'):
            assert c<0x1800000
            if c:u.mem_write(p,bytes(u.mem_read(b,c)) if k=='memcpy' else bytes([b&255])*c)
            return self.ret(p)
        if k=='snprintf':return self.ret(self.fmt(p,b,c))
        if k=='fopen':
            name=self.st(p)
            assert name.startswith('sdmc:/jak3ds/') and self.st(b)=='rb',(name,self.st(b))
            key=name.split('/')[-1];self.assets.append(key)
            if key in self.denied or (key in ALLOW and not (ARCHIVE/key).exists()):return self.ret()
            if key not in ALLOW:raise AssertionError(('asset',key,hex(lr)))
            fp=self.alloc('malloc',256);self.fs[fp]=[asset(key),0];return self.ret(fp)
        if k=='fread':
            a,i=self.fs[d];n=min(len(a)-i,b*c)
            assert b>0 and n>=0
            if n:u.mem_write(p,a[i:i+n])
            self.fs[d][1]+=n;return self.ret(n//b)
        if k in ('ftell','fclose','fseek','fgetc'):
            a,i=self.fs[p]
            if k=='ftell':return self.ret(i)
            if k=='fclose':del self.fs[p];return self.ret()
            if k=='fgetc':
                if i>=len(a):return self.ret(-1)
                self.fs[p][1]+=1;return self.ret(a[i])
            pos=(0,i,len(a))[c]+(b if b<0x80000000 else b-0x100000000)
            assert 0<=pos<=len(a)
            self.fs[p][1]=pos;return self.ret()
        if k in ('gk_logf','logLine'):
            self.messages.append(self.st(p)[:90]);return self.ret()
        if k in ('loadProgress','gk_cinema_voice_loading_yield'):return self.ret()
        if k in ('gk_source_startup_audio_frame_submitted','gk_source_opening_picture_submitted'):
            self.callbacks.append((k,p,b if 'opening' in k else 0));return self.ret()
        if k=='auth-done' or k=='world-done':
            self.event=k;u.emu_stop();return
        if k in ['C3D_DrawElements','C3D_DrawArrays']:
            self.draws.append((k,p,b,c,d));return
        if k in PHASES or k in ('gxCmdQueueAdd','GX_MemoryFill','C3D_FrameBufTransfer','C3Di_SplitFrame','shaderProgramConfigure','C3D_TexBind','loadMercFor','loadAnimFor'):
            if self.stage not in ('init','seed'):
                self.ops.append((k,lr));self.trigger(k)
                if k=='gxCmdQueueRun':
                    assert self.ngen==GEN
                    self.ngen+=1;self.events=[];self.done=self.ack=False;self.offset=len(self.issued)
                    self.batch=[bytes(u.mem_read(STORE+32*j,32))for j in range(self.fields()[1])]
                    if len(self.batch)==3:
                        typ,addr,n,*_=struct.unpack('<8I',self.batch[1])
                        if typ==0x1000101 and addr==CMDS and 0<n<=0x400000:
                            self.command=bytes(u.mem_read(addr,n))
            return
        if k in ('source_world_atlas_load','loadRealData','Mtx_PerspTilt','sceneInitFlight','source_load_heroes','source_visible_camera','source_power_cell_load_mode','GSPGPU_FlushDataCache'):return
        if k=='source_render_world':
            self.routes.append('world');self.world+=1;return
        if k=='gk_source_startup_position' and self.which=='startup':
            self.w(p,1);self.w(b,0);return self.ret(1)
        if k=='gk_source_opening_a_position' and self.which=='A':
            self.w(p,0);return self.ret(1)
        if k=='gk_source_opening_bc_position' and self.which in ('B','C','D2'):
            self.w(p,{'B':0,'C':1,'D2':3}[self.which]);self.w(b,43008 if self.which=='D2' else 0);return self.ret(1)
        if k=='gk_type_offset' and self.st(p)=='sidekick':return self.ret(0x9900)
        if k=='gk_sym_value' and self.st(p)=='*common-text*':return self.ret()
        if k=='gk_sym_value' and self.st(p) in ('entity-by-name','*misty-mood*','*time-of-day-proc*','*sky-tng-data*'):return self.ret()
        if k=='gk_type_offset' and self.st(p) in ('joint-control','string','fuel-cell','entity-actor','mood-context','time-of-day-proc'):return self.ret()
        if k=='sync':self.event='sync';u.emu_stop();return
        return super().hook(u,pc,size,k)
    def run(self,start,end):
        u=self.u
        while True:
            self.event=None
            try:u.emu_start(start,end,count=150000000)
            except Exception:
                print('fault',hex(u.reg_read(UC_ARM_REG_PC)),hex(u.reg_read(UC_ARM_REG_LR)),self.routes if hasattr(self,'routes')else '',self.assets[-5:],self.messages[-3:],self.ops[-6:]);raise
            pc=u.reg_read(UC_ARM_REG_PC)
            if self.event!='sync':
                assert self.event or pc==end,(hex(pc),self.ops[-5:])
                return
            assert pc in (0x4d5a9c,0x4d5d1c) and self.done and self.ack
            self.times.append(pc);ctx=u.context_save()
            # Dual VBlank delivery at the stock wait, on a separate test stack.
            self.irq(2);self.irq(3);u.context_restore(ctx);start=pc+4
    def segment(self,start,stop):self.run(start,stop)
    def context(self):
        s=0xc50000;u=self.u;u.reg_write(UC_ARM_REG_SP,s)
        u.reg_write(UC_ARM_REG_R10,nm['source_world_id']+248)
        self.w(s+216,0);self.w(s+224,0);self.w(s+164,EE)
        self.w(s+80,self.frames);self.w(s+168,self.title);self.w(s+196,FRAME)
    def reference(self):
        self.context();self.run(0x4c1430,0x4c1f94)
        if self.which=='world':
            assert self.event=='world-done' and self.u.reg_read(UC_ARM_REG_R0)==1
        else:assert self.event=='auth-done'
    def startup(self):
        self.context();self.run(0x4c1430,0x4c1458)
        self.startok=self.event=='auth-done'
        assert self.startok or self.event is None
    def step(self):
        u=self.u
        u.reg_write(UC_ARM_REG_SP,0xc80000);u.reg_write(UC_ARM_REG_R0,STATE);u.reg_write(UC_ARM_REG_LR,END)
        pc=nm['owner_step']
        while True:
            self.run(pc,END)
            if not self.event:break
            ctx=u.context_save();pc=u.reg_read(UC_ARM_REG_LR);ret=None
            if self.event=='startup':self.startup();ret=int(self.startok)
            elif self.event=='hp_software':
                assert self.state()==3 and self.done and self.ack and not self.read('inFrame')
                self.routes.append('fallback');self.raster=True;self.blit(u.reg_read(UC_ARM_REG_R0));self.raster=False
            else:raise AssertionError(self.event)
            u.context_restore(ctx)
            if ret is not None:u.reg_write(UC_ARM_REG_R0,ret)
        return RESULT[u.reg_read(UC_ARM_REG_R0)]

def parse_draws(buf):
    # PICA parameter/header encoding. Only account for real draw triggers.
    words=struct.unpack('<%dI'%(len(buf)//4),buf)
    i=0;n=None;draw=[]
    while i<len(words):
        h=words[i+1];ex=h>>20&2047
        for j in range(ex+1):
            r=(h&65535)+(j if h>>31 else 0)
            v=words[i+1+j if j else i]
            if r==0x228:n=v
            if r in (0x22e,0x22f):
                if not (v==1 and (h>>16&15)==15 and n):raise ValueError('invalid draw')
                draw.append((r,n))
        i+=2+ex+(ex&1)
    if i!=len(words) or not draw:raise ValueError('bad stream')
    return draw
def validate(t):
    # Strict offline issue evidence. Queue contents alone cannot earn EXACT.
    bad=[]
    def ck(ok,tag):
        if not ok:bad.append(tag)
    if len(t.batch)!=3 or t.command is None:return ['batch']
    fill,ls,display=[struct.unpack('<8I',x) for x in t.batch]
    ck(t.word(Q+20)==CMDS and t.word(Q+24)==0x100000 and t.allocated.get(CMDS)==0x400000,'allocation')
    ck(fill==(0x1000102,0x1f000000,0xff if t.which=='startup' else 0x203040ff,0x1f05dc00,0x1f300000,0,0x1f35dc00,0x2010201),'clear')
    ck(ls==(0x1000101,CMDS,len(t.command),0,0,0,0,0) and len(t.command)%16==0,'list')
    ck(display==(0x1000103,0x1f000000,B,0x19000f0,0x19000f0,0x1000,0,0),'transfer')
    ck(t.ring_results==[0,0,0],'submit-result')
    ck(t.kicks==['seed','new'],'kick')
    ck(t.word(RING)==0x303 and bytes(t.u.mem_read(RING+128,96))==b''.join(t.batch),'ring')
    ck(t.offset==3 and t.issued[3:]==t.batch and t.word(nm['cmdbuf_splits'])==0,'shape')
    ck(not t.bad_flush and (0x30000000,0x3200000) in t.flush,'cache')
    ck(t.command==t.u.mem_read(CMDS,len(t.command)),'cmd-changed')
    ck([k for k,v in t.ops if k in PHASES]==PHASES,'phases')
    ck([v for k,v in t.ops if k=='submit']==[0x4d9214]*3,'issuer')
    ck([v for k,v in t.ops if k=='gxCmdQueueAdd']==[0x4d9134,0x4d90c0,0x4d91a8],'add')
    ck(t.u.mem_read(TARGET+16,6)==struct.pack('<HHBB',240,400,0,3),'target')
    ck(t.key()=={'startup':29,'A':4,'B':6,'C':7,'D2':15,'world':2}[t.which],'stage')
    try:
        decoded=parse_draws(t.command)
        ck(decoded==[(0x22f,b) if k=='C3D_DrawElements' else (0x22e,c) for k,a,b,c,d in t.draws],'draws')
    except (ValueError,IndexError,struct.error):bad.append('malformed')
    return bad

