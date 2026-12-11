"""Stage only the six locally supplied containers needed for original Sandover.

Run the OpenGOAL extractor separately; this script never accesses a network,
ships the input or generated geometry, or writes outside the new output folder.
"""
from argparse import ArgumentParser
from hashlib import sha256
import json
from pathlib import Path
from zipfile import ZipFile

SOURCE = {
    "CGO/KERNEL.CGO": "d9db1f34eab7d3067e65f0e764407f8404a9934d52a7661e44e10083ee534045",
    "CGO/GAME.CGO": "cb5a2da8af2afd9f83d38c6a431e82a572d47d943f54f7dc744a4bd01805e727",
    "DGO/VI1.DGO": "14c2a62d2fd4eed903347b9802388cfe095232869075d604e3c3876d45774d49",
    "CGO/COMMON.CGO": "61041f72a795008bed282ff0899f4a7ccceca03ebc18331aef5ff07c80513258",
    "CGO/VILLAGEP.CGO": "a66ecad28f01d69b0aa8c532a6f724cd1714405743ea0d527cce7f3fade26eea",
    "CGO/WATER-AN.CGO": "3695fce41b9174902602c9bb44d903396e731d2c17f5df59232e5a58af85c056",
}

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument('archive',type=Path)
    p.add_argument('output',type=Path)
    a=p.parse_args()
    with ZipFile(a.archive) as z:
        data={k:z.read('jak3ds/'+Path(k).name) for k in SOURCE}
    for k,b in data.items():
        assert sha256(b).hexdigest()==SOURCE[k],k
    a.output.mkdir(mode=0o700)
    for k,b in data.items():
        out=a.output/k
        out.parent.mkdir(mode=0o700,exist_ok=True)
        with out.open('xb') as f:f.write(b)
    inputs={'dgo_names':list(SOURCE),'str_file_names':[],'str_texture_file_names':[],
            'object_file_names':[],'streamed_audio_file_names':[],'levels_to_extract':['VI1.DGO']}
    (a.output/'open-goal-inputs.json').write_text(json.dumps(inputs,indent=2)+'\n')
    print('All six original file hashes match; staged for private testing only.')

if __name__=='__main__':main()
