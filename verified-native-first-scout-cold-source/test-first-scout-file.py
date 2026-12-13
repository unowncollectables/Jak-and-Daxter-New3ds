"""Synthetic tests for exact mask, task stages, checksum, and cold evidence."""
from pathlib import Path
from runpy import run_path
from struct import iter_unpack, pack_into, unpack
api=run_path(str(Path(__file__).with_name("verify-first-scout-file.py")))
verify,check_cold=api["verify"],api["verify_cold"]
bank=bytearray(0x10800)
def finish():
    token=0
    for word, in iter_unpack("<I",bank[0x400:0x10400]):
        token=((token << 1)^(-1 if token&0x80000000 else 0)^word^0x12345678)&0xffffffff
    pack_into("<III",bank,0,1,token^0xedd1e666,0x12345678)
    bank[-0x400:]=bank[:0x400]

orb_float=0x41500000
for p,key,val,n,w in ((0x450,202,orb_float,0,0),(0x460,203,orb_float,0,0),
                     (0x470,204,0,1,1),(0x490,300,0,96,16)):
    pack_into("<QIHH",bank,p,val,n,w,key)
bank[0x480]=13
cell=0x4a0+92*16
scout=0x4a0+95*16
bank[scout:scout+2]=b"\x02\x01"
pack_into("<H",bank,cell+8,0x120)
finish()
data=bytes(bank)
assert verify(data)[:2] == (1,1)
for x,value in ((scout,1),(scout+1,2),(scout+1,3),(scout+1,0),(cell+9,0),(0x480,12)):
    bank[:]=data
    bank[x]=value
    finish()
    try:
        verify(bytes(bank))
    except ValueError:
        pass
    else:
        raise AssertionError("Accepted wrong original progress")
bank[:]=data
bank[-1]=0xff
try:
    verify(bytes(bank))
except ValueError:
    pass
else:
    raise AssertionError("Accepted unmatched native headers")

log=("Verified all 13 native counters immediately on the actual cold load: tested\n"
     "First earned Cell and Scout Fly persisted; original actors stayed collected: cells=1 orbs=13 flies=1 "
     "aid=18827 status=2abc perm=5c000004 aid=17627 status=2abc perm=5f000004\n"
     "Exact first Scout Fly, first Cell and 13 earned Orbs survived a full cold restart; normal control returned.\n")
assert check_cold(data,data,log)[:2]==(1,1)
for candidate,report in ((bytes(bank),log),(data,log.replace("orbs=13","orbs=10")),
                         (data,log.replace("5f000004","5f000000")),(data,log.split("Exact first")[0])):
    try:
        check_cold(data,candidate,report)
    except ValueError:
        pass
    else:
        raise AssertionError("Accepted insufficient cold evidence")
print("First Scout bank tests passed, including wrong crate bit and absent normal movement.")
