#!/usr/bin/env python3
"""Fail-closed local Azahar evidence gate. No playback or game writes."""
import argparse
from hashlib import sha256
import json
from pathlib import Path, PurePosixPath
import re
import secrets
import sys
import zipfile
from importlib import import_module

SD='home/share/azahar-emu/sdmc'
GUEST=SD+'/jak3ds/jakp0-s2-log.txt'
WINDOWS_SD='user/sdmc'
LAYOUTS={'xdg':SD,'windows':WINDOWS_SD}
PRE='qa-stock-orb-preflight.json'
REC=re.compile(r'^QA ORB ROUTE ([a-z0-9-]+) (.+)$',re.M)

def require(ok,msg):
    if not ok: raise ValueError(msg)
def digest(b): return sha256(b).hexdigest()
def filehash(p):
    with p.open('rb') as f:
        h=sha256()
        for block in iter(lambda:f.read(1<<20),b''):h.update(block)
        return h.hexdigest()
def bundle(zip_path,member,build,pb):
    with zipfile.ZipFile(zip_path) as z:
        names=[m.filename for m in z.infolist() if not m.is_dir()]
        require(len(names)==len(set(n.casefold() for n in names)),'duplicated ZIP file names')
        require(member in names and member.startswith('cias/') and member.endswith('.cia'),'missing named CIA')
        require(all('\\' not in n and not PurePosixPath(n).is_absolute() and
                    not any(x in ('..','.', '') for x in n.split('/')) for n in names),'unsafe ZIP file name')
        payload={}
        for n in names:
            if not n.startswith('jak3ds/'):continue
            require(not re.search(r'(^|/)(saves?3ds|saves?|slot[^/]*|config\.txt)(/|$)',n,re.I) or
                    n=='jak3ds/config.txt','seed save in ZIP')
            payload[n]=digest(z.read(n))
        require(payload and z.testzip() is None,'corrupt ZIP or no SD payload')
        cia=z.read(member)
    info=pb.parse_cia(cia)
    require(info['tmd_version_raw']==build and info['tmd_title_id']==0x0004000004a4d000,'wrong CIA identity')
    require(info['tmd_hash_ok'] and info['content_info_hash_ok'] and info['exefs_files'] and
            all(x['hash_ok'] for x in info['exefs_files']),'CIA integrity check failed')
    _,_,_,ncch,_,_=pb._cia_sections(cia)
    return {'build':build,'zip_sha256':filehash(zip_path),'cia_member':member,
            'cia_sha256':digest(cia),'cxi_sha256':digest(ncch),'sd':payload}
def inventory(root):
    result={}
    for p in root.rglob('*'):
        require(not p.is_symlink(),'profile has a symlink')
        if p.is_file():result[p.relative_to(root).as_posix()]=filehash(p)
    return result
def preflight(root,cxi,identity,layout="xdg"):
    require(not cxi.is_symlink() and filehash(cxi)==identity['cxi_sha256'],'program differs from named CIA')
    require(not any((root/x).exists() for x in ('host.log','exit',PRE)),'prior replay receipts')
    sd=Path(LAYOUTS[layout])
    start, *tail = sd.parts
    want={(Path(*tail)/k).as_posix():v for k,v in identity['sd'].items()}
    require(inventory(root/start)==want,
            'cold profile not exactly the bundled payload (including any prior save or restore)')
    with (root/PRE).open('x',encoding='utf-8') as f:
        json.dump({'nonce':secrets.token_hex(16),'identity':identity,'layout':layout},f,sort_keys=True)
def fields(s):
    kv=[v.split('=',1) for v in s.split()]
    require(all(len(p)==2 and p[0] and p[1] for p in kv),'malformed route field')
    out=dict(kv)
    require(len(out)==len(kv),'duplicate route field')
    return out
def route(guest,host):
    expected=['title','new-game','opening-a','opening-b','opening-c','opening-d1','opening-d2','opening-finish','training','orb-before','orb-draw','orb-collected','journal-draw','orb-still-collected']
    rows=[]
    for tag,s in REC.findall(guest):
        rows.append((tag,fields(s)))
    require(len(rows)==sum(l.startswith("QA ORB ROUTE ") for l in guest.splitlines()) and [k for k,_ in rows]==expected,'route incomplete, duplicated or out of order')
    r=dict(rows)
    f=[int(x['frame']) for _,x in rows]
    require(f[0]>=0 and all(x<=y for x,y in zip(f,f[1:])),'non-monotonic native route')
    require(r['title'].get('original')=='1' and r['new-game'].get('fresh')=='1',
            'not original title into fresh New Game')
    require(all(r[x].get('original')=='1' and int(r[x]['draws'])>0
                for x in ('opening-a','opening-b','opening-c','opening-d1','opening-d2')) and r['opening-finish'].get('original')=='1',
            'missing original opening render or completion')
    require(guest.splitlines().count('SOURCE Field Journal assets verified')==1,
            'named Field Journal assets did not load exactly once')
    require(r['training'].get('level')=='training' and r['training'].get('control')=='native',
            'native Geyser Rock entry/control missing')
    b,c,j,s=(r[x] for x in ('orb-before','orb-collected','journal-draw','orb-still-collected'))
    aid=r['orb-draw']['aid']
    require(int(aid)>0 and all(x['aid']==aid for x in (b,c,s))
            and r['orb-draw'].get('stock')=='1' and int(r['orb-draw']['draws'])>0,'not the same visibly drawn stock Orb')
    require(int(b['perm'],16)&4==0 and all(int(x['perm'],16)&4 for x in (c,s)),'original actor collected flag not set once')
    for k in ('wallet','lifetime','local'):
        require(int(b[k])>=0 and int(c[k])==int(b[k])+1 and c[k]==s[k],k+' not a single persistent increment')
    require(c.get('native_event')=='1' and int(c['collect_events'])==1 and s['collect_events']=='1',
            'original collect event absent or duplicated')
    require(j.get('visible')=='1' and j['orbs']==c['lifetime'],'Journal did not draw updated native lifetime total')
    require(int(s['frame'])-int(c['frame'])>=120,'duplicate check not long enough')
    require(re.search(r'^QA New Game step=\d+$',host,re.M) and
            not re.search(r'^QA (Load Game|RESTORE|SAVE|warp|placement)\b',host,re.M|re.I),
            'host log is not normal fresh New Game only')
    require(not re.search(r'Exception Type|data abort|prefetch abort|one diagnostic placement|QA ACTIVATION.*PLACE',guest+host,re.I),
            'abort or synthetic placement in replay logs')
def check(root,cxi,identity,layout="xdg"):
    require(not cxi.is_symlink() and filehash(cxi)==identity['cxi_sha256'],'post-run program identity mismatch')
    pre=json.loads((root/PRE).read_text())
    require(pre['identity']==identity and pre.get('layout','xdg')==layout,'cold profile and exact package do not match')
    host=(root/'host.log').read_text()
    sd=LAYOUTS[layout]
    guest=(root/sd/'jak3ds/jakp0-s2-log.txt').read_text()
    receipt=f"QA EXEC nonce={pre['nonce']} cxi_sha256={identity['cxi_sha256']}"
    require(host.splitlines().count(receipt)==1,'host replay launch identity missing')
    require((root/'exit').read_text().strip()=='0' and
            len(re.findall(r'^QA END frames displayed [1-9]\d*$',host,re.M))==1 and
            guest.strip().endswith('EXIT clean'),'incomplete replay')
    require(re.findall(r'^Jak and Daxter 3DS private (?:preview|recovery) build (\d+)$',guest,re.M)==[str(identity['build'])],
            'missing/mixed/wrong guest build')
    require(all(filehash(root/sd/k)==v for k,v in identity['sd'].items()),'staged SD payload changed')
    route(guest,host)
def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('mode',choices=('pre','check'))
    for n in ('zip','cxi','run','builder'):p.add_argument('--'+n,required=True,type=Path)
    p.add_argument('--member',required=True)
    p.add_argument('--build',required=True,type=int)
    p.add_argument('--layout',choices=LAYOUTS,default='xdg')
    q=p.parse_args()
    try:
        sys.path.insert(0,str(q.builder.resolve()))
        identity=bundle(q.zip,q.member,q.build,import_module('pb.cia'))
        (preflight if q.mode=='pre' else check)(q.run,q.cxi,identity,q.layout)
    except (OSError, ValueError, KeyError, TypeError, ImportError, zipfile.BadZipFile) as e:
        print('FAIL:',e,file=sys.stderr);return 1
    print('PASS',q.mode,q.build)
    return 0
if __name__=='__main__':raise SystemExit(main())
