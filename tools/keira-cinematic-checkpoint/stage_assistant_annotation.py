"""Wrap exactly eleven verified local stream chunks for linked data inspection."""
from hashlib import sha256
import json
from pathlib import Path
from struct import unpack_from, pack
import argparse

p=argparse.ArgumentParser(description=__doc__)
p.add_argument("original_stream",type=Path)
p.add_argument("directory",type=Path)
p.add_argument("obj_names",type=Path,help="Original OpenGOAL game 1 object map")
args=p.parse_args()
a=args.original_stream.read_bytes()
assert sha256(a).hexdigest()=="9cd972f8d3c4baa3257e7f80082d5030bd54cfd7dceaa5031626b75261a14525"
items=unpack_from("<128I",a)
assert [i for i,n in enumerate(items[64:]) if n]==list(range(11))
scene="assistant-introduction-blue-eco-switch"
dgo=bytearray(pack("<I60s",11,b"ASK1.DGO"))
for i in range(11):
    offset,n=items[i]*2048,items[64+i]
    payload=a[offset:offset+n]
    assert len(payload)==n and payload[:4]==b"\xff"*4
    dgo+=pack("<I60s",n,f"{scene}+{i}".encode())+payload+bytes(-n%16)
m=json.loads(args.obj_names.read_text())
r=[x for x in m if x[0].startswith(scene+"+")]
assert len(r)==11
for x in r:
    x[0]+="-ag";x[2]=2;x[3]=["ASK1"]
args.directory.mkdir(parents=True)
(args.directory/"DGO").mkdir()
with (args.directory/"DGO/ASK1.DGO").open("xb") as f:
    f.write(dgo)
(args.directory/"all_objs-assistant-local.json").write_text(json.dumps(m)+"\n")
(args.directory/"inputs-private-assistant-scene.json").write_text(json.dumps({
    "dgo_names":["DGO/ASK1.DGO"],"str_file_names":[],"str_texture_file_names":[],
    "object_file_names":[],"streamed_audio_file_names":[],"levels_to_extract":[]
})+"\n")
