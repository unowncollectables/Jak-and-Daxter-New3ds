"""Analyze the exact unencrypted test-build's program sections, read only."""
import argparse, hashlib, struct
from pathlib import Path
from zipfile import ZipFile

def u32(buf,n): return struct.unpack_from('<I',buf,n)[0]

def checked_slice(buf,pos,size):
    assert pos>=0 and size>=0 and pos+size<=len(buf), (pos,size)
    return buf[pos:pos+size]

def backwards_lz(code):
    compressed_and_hdr, extra=struct.unpack_from('<II',code,len(code)-8)
    header=compressed_and_hdr>>24
    span=compressed_and_hdr&0xffffff
    assert 8 <= header <= span <= len(code) and extra <= 32*1024*1024
    out = bytearray(code) + bytearray(extra)
    min_read_index=len(code)-span
    src=len(code)-header
    dest=len(out)
    while dest>min_read_index:
        assert src>min_read_index and src<=dest,(src,dest)
        src-=1
        flags=out[src]
        for _ in range(8):
            if dest==min_read_index: break
            if flags&0x80:
                assert src-2>=min_read_index,(src,dest)
                src-=2
                info=struct.unpack_from('<H',out,src)[0]
                count=(info>>12)+3
                back=(info&0xfff)+3
                assert dest-count>=min_read_index and dest-1+back<len(out),(dest,count,back)
                for _ in range(count):
                    dest-=1
                    assert dest>=src
                    out[dest]=out[dest+back]
            else:
                assert src>min_read_index
                src-=1
                dest-=1
                assert dest>=src
                out[dest]=out[src]
            flags=(flags << 1) & 0xff
    assert src==min_read_index,(src,min_read_index)
    return bytes(out)

def analyze(cia):
    if cia[:4]!=b'\x20\x20\0\0': raise ValueError('Not the expected exact installer')
    hs, cert, ticket, tmd, size = u32(cia,0),u32(cia,8),u32(cia,12),u32(cia,16),u32(cia,24)
    offset=sum((s+63)&~63 for s in (hs,cert,ticket,tmd))
    n=checked_slice(cia,offset,size)
    assert n[0x100:0x104]==b'NCCH'
    assert len(n)==u32(n,0x104)*512
    assert n[0x18f]&4
    header=checked_slice(n,0x200,0x400)
    assert hashlib.sha256(header).digest()==n[0x160:0x180]
    ex_pos,ex_size = u32(n,0x1a0)*512, u32(n,0x1a4)*512
    exe=checked_slice(n,ex_pos,ex_size)
    assert hashlib.sha256(exe[:u32(n,0x1a8)*512]).digest()==n[0x1c0:0x1e0]
    assert exe[:8]==b'.code\0\0\0'
    c=checked_slice(exe,0x200+u32(exe,8),u32(exe,12))
    assert hashlib.sha256(c).digest()==exe[0x1e0:0x200]
    flags=header[13]
    program=backwards_lz(c) if flags&1 else c
    segs=[struct.unpack_from('<III',header,off) for off in (0x10,0x20,0x30)]
    assert sum(page for _,page,_ in segs)*4096==len(program),segs
    return program,segs

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('installer',type=Path)
    p.add_argument('dump',type=Path)
    a=p.parse_args()
    program,segs=analyze(a.installer.read_bytes())
    a.dump.write_bytes(program)
    print('Verified text / read-only data / writable data:',[(hex(v),n,hex(s)) for v,n,s in segs])
    print('Program SHA-256',hashlib.sha256(program).hexdigest())
