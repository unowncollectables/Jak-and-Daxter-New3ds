from reader import *
import subprocess,sys
seed=(root/'jak-64938-fix/receipts/64940-private-QA-arrival-slot1.a').read_bytes()
assert sha(seed)=='bd0c3e8ba0d0ca4f60db2c3dfe5fe80ab1cb829e1e59347ea559a406bd37190a'
base='/mnt/e/DotWork/jak-f120-offline'
def run(m,view=b''):
    p=subprocess.run(['wsl.exe','--cd',base,'--exec','/usr/bin/env',*[k+'='+base+'/tmp' for k in ['TMPDIR','TEMP','TMP','HOME']],'/usr/bin/qemu-arm','-cpu','arm1176','./tmp/frame.elf'],input=struct.pack('<I',m)+seed+view,stdout=subprocess.PIPE,timeout=40)
    z=p.stdout
    if m<4 or p.returncode:print('ARM exit',p.returncode,len(z),flush=True)
    if len(z)<64:raise SystemExit(1)
    h=struct.unpack_from('<16I',z)
    if m<4:print('ARM capture',h)
    emitted=list(struct.iter_unpack('<6I',z[64:64+24*h[1]]))
    for i,(r,o) in enumerate(zip(ranges if m<3 else [],emitted)):
        if tuple(r[:4]+[r[7],r[6]])!=o:
            print('first different range',i,r,o);break
    assert p.returncode==0
    return h,emitted,z[64+24*h[1]:]
def paired():
    A,B,A2=[run(m) for m in [1,2,1]]
    assert A==A2
    for h,em,p in (A,B):
        assert h[1:4]==(512,512,316912) and h[5:8]==(0,512,0) and h[11]==512
        assert em==[tuple(r[:4]+[r[7],r[6]]) for r in ranges]
        assert len(p)==96+struct.unpack_from('<I',p,40)[0]
    a,b=A[2],B[2]
    assert a[:96]==b[:96] and A[0][9:14]==B[0][9:14]
    diff=[i for i in range(0,len(a)-96,4) if a[i+96:i+100]!=b[i+96:i+100]]
    i=A[0][9]
    assert diff==[4*(i+2),4*(i+3)]
    for h,em,p in (A,B):
        assert struct.unpack_from('<4I',p,96+i*4)==(3,0x802f0065,h[14],h[15])
        assert struct.unpack_from('<2I',p,96+h[0]*4)==(0,0x802f0065)
    print('PASS independently enumerated 512/316912 exact metadata, A/A identical, A/B only two coordinate words', [i//4 for i in diff], 'GX list bytes',len(a)-96)
    Path('tmp/sdk.bin').write_bytes(b''.join(struct.pack('<8I',*x[0][8:]) for x in (A,B)))
    Path('tmp/commands.bin').write_bytes(a[:96]+b[:96])
    return A
if __name__=='__main__':
    A=paired()
    C=run(3)

