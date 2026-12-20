"""Private receipt runner. Run with -B and the pinned wheel beneath tmp."""
from pathlib import Path
import subprocess,sys,os
root=Path('E:/DotWork/jak-f120-offline')
assert __debug__ and root==Path.cwd() and all(Path(os.environ[k]).resolve()==root/'tmp' for k in ('TEMP','TMP','TMPDIR'))
prior=None
for g in ('120','121'):
    result=subprocess.run([sys.executable,'-B','-u','lifecycle_test.py',g],text=True,stdout=subprocess.PIPE)
    lines=result.stdout.splitlines()
    if result.returncode or lines[-1]!='PASS lifecycle suite':
        print(lines[-5:]);raise RuntimeError((g,result.returncode))
    assert prior is None or lines[1:]==prior
    prior=lines[1:]
    path=root/f'lifecycle-{g}.txt'
    assert not path.is_symlink()
    path.write_text(result.stdout,encoding='ascii')
    print(path.name,'verified',sum(i.startswith('PASS ') for i in lines)-1,'receipt rows',flush=True)
