"""Create a disposable native save with only its stock continue name changed."""
from pathlib import Path
from struct import pack_into
from sys import argv

# Use existing tools/village-sector-checkpoint/bank_check.py.
from bank_check import checksum,inspect


def seed(src,dst):
    b,g,(y,n),f=inspect(src)
    assert b[y:y+n].split(b'\0')[0]==b'training-start'
    name=b'beach-start\0'
    assert (len(name)+15)//16==(n+15)//16  # preserve other block offsets
    b[y:y+n]=name.ljust(n,b'\0')
    pack_into('<I',b,y-8,len(name))
    for o in (0,0x10400): pack_into('<I',b,o+4,checksum(b[0x400:0x10400]))
    with dst.open('xb') as out: out.write(b)
    fresh,ng,_,nf=inspect(dst)
    assert fresh==b and ng==g and nf==f


if __name__=="__main__":
    seed(*map(Path,argv[1:]))
