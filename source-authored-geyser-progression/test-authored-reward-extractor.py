"""Synthetic ISO test. This fixture does not contain any original game data."""
from hashlib import sha256
from io import BytesIO
from pathlib import Path
import runpy
from struct import pack_into, pack
from tempfile import TemporaryDirectory

api=runpy.run_path(str(Path(__file__).with_name('extract-original-reward-streams.py')))
assert api['FIRST_REWARD']==('FUCV3','FUCV7')
S=2048
disc=bytearray(40*S)

def entry(name, sector, size, folder=False):
    n=33+len(name)+(len(name)%2==0)
    b=bytearray(n);b[0]=n;b[25]=2 if folder else 0;b[32]=len(name);b[33:33+len(name)]=name
    pack_into('<I',b,2,sector);pack_into('>I',b,6,sector)
    pack_into('<I',b,10,size);pack_into('>I',b,14,size)
    return b

def write(sector,data):
    disc[sector*S:sector*S+len(data)]=data

t=bytearray(S)
t[:7]=b'\x01CD001\x01'; b=entry(b'\x00',20,S,True);t[156:156+len(b)]=b
write(16,t)
write(20,entry(b'STR',21,S,True)+entry(b'GAME-AUDIO',22,S,True))
names=api['FIRST_REWARD']; expected={}; voices={}
for i, name in enumerate(names):
    sector=25+3*i
    blob=bytearray(3*S)
    pack_into('<II',blob,0,1,2);pack_into('<II',blob,256,110,36)
    blob[S:S+110]=bytes([31+i])*110
    blob[2*S:2*S+36]=bytes([63+i])*36
    write(sector,blob)
    expected[name+'.STR']=(sha256(blob).hexdigest(),110,36)
    payload=32+16*i
    v=bytearray(48+payload);v[:4]=b'VAGp'
    pack_into('>II',v,12,payload,48000)
    v[48:]=bytes([9+i])*payload
    voices[name]=bytes(v)
    write(33+i,v)
write(21,b''.join(entry((n+'.STR;1').encode(),25+i*3,3*S) for i,n in enumerate(names)))
write(22,entry(b'VAGDIR.AYB;1',32,28)+entry(b'VAGWAD.ENG;1',33,2*S))
write(32,pack('<I',2)+b''.join(pack('<8sI',n.encode(),i) for i,n in enumerate(names)))
api['ENGLISH'].update({n:(len(v),sha256(v).hexdigest()) for n,v in voices.items()})
with TemporaryDirectory() as temp:
    p=Path(temp)/'synthetic.iso';p.write_bytes(disc)
    got=api['source_bytes'](p,expected,len(disc))
    assert set(got)==set(expected)
    for n,b in got.items():assert sha256(b).hexdigest()==expected[n][0]
assert api['english_reward'](BytesIO(disc),len(disc))=={n+'.VAG':v for n,v in voices.items()}
disc[34*S+52]^=0xff
try:
    api['english_reward'](BytesIO(disc),len(disc))
except ValueError as e:
    assert 'checksum/header mismatch at FUCV7' in str(e)
else:
    raise AssertionError('Corrupt audio admitted')
print('PASS exact selected movie extents, nested English index, and corrupt audio rejection')
