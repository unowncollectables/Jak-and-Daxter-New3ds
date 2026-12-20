"""Run serially because the controller uses one temporary link output."""
from pathlib import Path
import sys,os,subprocess
root=Path('E:/DotWork/jak-f120-offline')
assert __debug__ and root==Path.cwd()
assert all(Path(os.environ[k]).resolve()==root/'tmp' for k in ('TMP','TEMP','TMPDIR'))
tests={'success':('native-','PASS all native success comparisons'),'interrupt':('native-interrupt-','PASS interrupted native tests')}
for name in sys.argv[1:] or tests:
    prefix,end=tests[name]
    for gen in ('120','121'):
        result=subprocess.run([sys.executable,'-B','-u','native_'+name+'_test.py',gen],stdout=subprocess.PIPE,text=True)
        if result.returncode or result.stdout.strip().splitlines()[-1]!=end:
            print(result.stdout[-1600:]);raise RuntimeError((name,gen,result.returncode))
        file=root/(prefix+gen+'.txt')
        assert not file.is_symlink()
        file.write_text(result.stdout,encoding='ascii')
        print(file.name,end,flush=True)
