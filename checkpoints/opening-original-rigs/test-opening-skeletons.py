"""Test extraction order and fail-closed behavior without game input."""
from pathlib import Path
import subprocess
import sys
import tempfile
script=Path(__file__).with_name('append-opening-skeletons.py')
with tempfile.TemporaryDirectory() as temp:
    base=Path(temp)
    root=base/'open'
    data=root/'goal_src/jak1/engine/data/art-elts.gc'
    data.parent.mkdir(parents=True)
    paths={'sage':'village1/sage.gc','fishermans-boat':'village1/fishermans-boat.gc',
           'sidekick-human':'misty/sidekick-human.gc'}
    directory=[]
    skeletons=[]
    for name,rel in paths.items():
        f=root/'goal_src/jak1/levels'/rel
        f.parent.mkdir(parents=True,exist_ok=True)
        part=f'(defskelgroup *{name}-sg* (object (more (nesting))))'
        f.write_text(f';; unrelated\n{part}\n(define unrelated #f)\n')
        directory.append(f'(def-art-elt {name}-ag {name}-form 42)')
        skeletons.append(part)
    data.write_text('\n'.join(['(def-art-elt another-ag extraneous 9)',*directory])+'\n')
    src=base/'input.gc'
    before='(in-package goal)\n'
    src.write_text(before)
    target=base/'output.gc'
    def run(i,o): return subprocess.run([sys.executable,str(script),str(i),str(root),str(o)],capture_output=True)
    assert run(src,target).returncode==0
    assert target.read_text()==before+'\n\n'+'\n\n'.join(x for pair in zip(directory,skeletons) for x in pair)+'\n'
    assert run(src,target).returncode!=0
    assert run(target,base/'duplicated.gc').returncode!=0
    assert not (base/'duplicated.gc').exists()
    data.write_text('\n'.join(directory[:-1]))
    assert run(src,base/'missing.gc').returncode!=0
    assert not (base/'missing.gc').exists()
print('Original asset directory precedes each descriptor; duplicate and missing inputs rejected')
