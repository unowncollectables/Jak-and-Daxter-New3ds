"""Private test only. No patch installed by candidate.py. Run after check.ps1."""
from pathlib import Path
import os,subprocess,inspect,sys,contextlib,io
import exercise
from verify import verify
r=Path(__file__).resolve().parent
assert Path.cwd()==r==Path(r'E:\DotWork\jak-f120-offline')
for k in ['TMP','TEMP','TMPDIR','HOME']:os.environ[k]=str(r/'tmp')
def variant():
    s=Path('trim.inc').read_text()
    s=s.replace('    unsigned left=0,','    unsigned edge[2]={0},remaining=LIMIT;\n    unsigned left=0,')
    s=s.replace('            if(!skip)break;',Path('refine.inc').read_text())
    s=s.replace('    if(first>=stop||(!first&&stop==n))return false;','''    unsigned lo_i=first+edge[0],hi_i=stop-edge[1];
    if(left==right||lo_i>=hi_i){lo_i=0;hi_i=3;}
    if(!lo_i&&hi_i==n)return false;''').replace('(TrimRange){first,stop-first}', '(TrimRange){lo_i,hi_i-lo_i}')
    harness=Path('rebuild.h').read_text().replace('#include "trim.inc"','static unsigned checked_tri,exhausted;\n'+s)
    driver=Path('frame.c').read_text().replace('#include "rebuild.h"',harness)
    driver=driver.replace('failures,qvw.header.n,qvw.header.invalid','failures,checked_tri,exhausted')
    Path('tmp/refined.c').write_text(driver)
    line=next(line for line in Path('check.ps1').read_text().splitlines() if ' frame.c tmp/data.s' in line and 'GAP_LIMIT' not in line)
    return line[2:].replace('frame.c','-I. tmp/refined.c').replace("'",'').replace('tmp/frame.elf','tmp/refined.elf').split()
cmd=variant()
exec(inspect.getsource(exercise.run).replace('frame.elf','refined.elf'),vars(exercise))
def pair(limit,pose=None):
    with contextlib.redirect_stdout(io.StringIO()):
        if pose is None:a,c=exercise.run(1),exercise.run(3)
        else:
            from poses import matrix
            from verify import rows,struct
            v=matrix(pose)
            a,c=exercise.run(4,v),exercise.run(5,v)
        assert a[0][:3]==c[0][:3] and a[0][5]==c[0][5]==0
    print('pose',pose if pose!=None else 'captured','limit',limit,'tested triangles',c[0][6],'budget stops',c[0][7],'single-triangle draws',sum(span[3]==3 for span in c[1]),flush=True)
    return verify(a,c) if pose is None else verify(a,c,rows(struct.unpack('<16I',v)))
poses='--poses' in sys.argv
for limit in ((512,) if poses else (32,96,256,512,1024,4096)):
    subprocess.run(cmd+['-DLIMIT='+str(limit)],check=True,stderr=subprocess.PIPE)
    measured=pair(limit)
    if limit==512:
        assert measured==22973
        if poses:
            total=sum(pair(limit,i) for i in range(24))
            print('PASS 24 synthetic views, no extra draws or words, omitted',total)


