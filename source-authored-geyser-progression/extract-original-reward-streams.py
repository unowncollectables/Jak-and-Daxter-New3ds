#!/usr/bin/env python3
"""Extract only the original reward streams from the owner's matching disc."""

from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import unpack_from

SECTOR=2048
EXPECTED_ISO_SIZE=1460305920
ORIGINAL={
  "FUCV2.STR": [
    "ca14f4a731af3344efa42c8631d7b6014648b00f1bea95150afc459b4fd5bbfc",
    79872,
    79872
  ],
  "FUCV3.STR": [
    "cee95c2809411ee510a85079f8beb601818de4103e1236f25a2ec9d7e692220d",
    167936,
    159744
  ],
  "FUCV4.STR": [
    "befb1d611126cf9c6d026e78e0e1dd694dfc4441ec3ab80c77f201d84cf1aa18",
    124928,
    135168
  ],
  "FUCV5.STR": [
    "a3e3bd2b40900668df492433033db45a55b55e303869b75e84dbe92d2e1b592f",
    108544,
    79872
  ],
  "FUCV6.STR": [
    "5cba8e375064438bb1bce1c882808ac8b421e59733c4a50d659adf06a6841bbe",
    153600,
    149504
  ],
  "FUCV7.STR": [
    "4fd4d380279f2185afcf9769b494f775b2bbc22ed999091704948e75002be353",
    145408,
    149504
  ],
  "FUCV8.STR": [
    "995f90c8bd9f0d7e393863b807234c0d918e72cf451d2cf0fcbcc470d5a38877",
    147456,
    149504
  ],
  "FUCVICTO.STR": [
    "bcb85f52dda44f7f67f25980cb37d618776a2e6fbe6cb1d8c8f2cd289cd51362",
    71680,
    75776
  ]
}

def read_at(f,offset,size,limit):
    if not 0<=offset<limit or not 0<size<=2**21 or offset+size>limit:
        raise ValueError('Out-of-bounds or oversized original ISO record')
    f.seek(offset)
    data=f.read(size)
    if len(data)!=size:raise ValueError('Short original ISO')
    return data

def find_dir(folder,name,directory):
    for i in range(0,len(folder),SECTOR):
        at=i
        while at<min(i+SECTOR,len(folder)) and folder[at]:
            n=folder[at]
            if n<34 or at+n>min(i+SECTOR,len(folder)):
                raise ValueError('Invalid original ISO directory record')
            extent=unpack_from('<I',folder,at+2)[0]
            size=unpack_from('<I',folder,at+10)[0]
            d=bool(folder[at+25]&2)
            ln=folder[at+32]
            if 33+ln>n:raise ValueError('Invalid original ISO filename length')
            raw=folder[at+33:at+33+ln]
            at+=n
            if raw in (b'\x00',b'\x01'):continue
            key=raw.decode('ascii').split(';',1)[0]
            if key==name and d==directory:
                return extent,size
    raise ValueError(f'Missing original ISO entry {name}')

def source_bytes(iso,expected=ORIGINAL,iso_size=EXPECTED_ISO_SIZE):
    if iso.stat().st_size!=iso_size:raise ValueError('Use the matching original USA revision')
    with iso.open('rb') as f:
        v=read_at(f,16*SECTOR,SECTOR,iso_size)
        if v[:6]!=b'\x01CD001':raise ValueError('Not the expected original ISO9660 disc layout')
        root,root_len=unpack_from('<I',v,158)[0],unpack_from('<I',v,166)[0]
        d,sz=find_dir(read_at(f,root*SECTOR,root_len,iso_size),'STR',True)
        entries=read_at(f,d*SECTOR,sz,iso_size)
        results={}
        for name,(digest,n0,n1) in expected.items():
            o,n=find_dir(entries,name,False)
            data=read_at(f,o*SECTOR,n,iso_size)
            a,b=unpack_from('<II',data)
            if a!=1 or b<=a or unpack_from('<II',data,256)!=(n0,n1) or n0+a*SECTOR>n or n1+b*SECTOR>n:
                raise ValueError(f'Original reward sectors did not match {name}')
            if sha256(data).hexdigest()!=digest:raise ValueError(f'Disc data checksum mismatch at {name}')
            results[name]=data
    return results

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument('iso',type=Path)
    p.add_argument('private_output',type=Path)
    a=p.parse_args()
    results=source_bytes(a.iso)
    a.private_output.mkdir(exist_ok=False)
    for name,blob in results.items():
        with (a.private_output/name).open('xb') as f:f.write(blob)
        print(name,len(blob),sha256(blob).hexdigest())
if __name__=='__main__':main()
