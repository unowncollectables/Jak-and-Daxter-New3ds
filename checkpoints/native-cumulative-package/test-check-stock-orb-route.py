import runpy,tempfile,json,sys
from pathlib import Path
m=runpy.run_path(str(Path(__file__).with_name('check-stock-orb-route.py')))
def reject(fn,*args):
    try: fn(*args)
    except (ValueError,KeyError): return
    raise AssertionError('accepted invalid evidence')
rows=[
('title','original=1'),('new-game','fresh=1'),
('opening-a','original=1 draws=31'),('opening-b','original=1 draws=31'),
('opening-c','original=1 draws=31'),('opening-d1','original=1 draws=31'),
('opening-d2','original=1 draws=31'),('opening-finish','original=1'),
('training','level=training control=native'),
('orb-before','aid=17601 wallet=0 lifetime=0 local=0 perm=00'),
('orb-draw','aid=17601 stock=1 draws=1'),
('orb-collected','aid=17601 wallet=1 lifetime=1 local=1 perm=04 native_event=1 collect_events=1'),
('journal-draw','visible=1 orbs=1'),
('orb-still-collected','aid=17601 wallet=1 lifetime=1 local=1 perm=04 collect_events=1')
]
route='SOURCE Field Journal assets verified\n'+'\n'.join('QA ORB ROUTE '+name+' frame='+str(450 if i==13 else i*30)+' '+s for i,(name,s) in enumerate(rows))
header='Jak and Daxter 3DS private recovery build 64905\n'
host='QA New Game step=123\nQA END frames displayed 16000\n'
check=m['route']
check(route,host)
for a,b in [('orbs=1','orbs=0'),('native_event=1','native_event=0'),
            ('collect_events=1','collect_events=2'),('original=1 draws=31','original=1 draws=0'),
            ('frame=450','frame=300'),('stock=1','stock=0'),('aid=17601 stock=1','aid=17602 stock=1'),
            ('opening-finish','opening-gap'),('opening-d2','opening-gap'),
            ('SOURCE Field Journal assets verified','SOURCE Field Journal assets missing or invalid')]:
    reject(check,route.replace(a,b),host)
reject(check,route,host+'QA RESTORE 1\n')
reject(check,route+'\nQA ORB ROUTE orb-draw malformed bad\n',host)
with tempfile.TemporaryDirectory() as d:
    r=Path(d); cxi=r.parent/(r.name+'.cxi')
    try:
        cxi.write_bytes(b'cxi')
        ident={'build':64905,'cxi_sha256':m['digest'](b'cxi'),'sd':{'jak3ds/a':m['digest'](b'a')}}
        sd=r/m['SD']/'jak3ds'
        sd.mkdir(parents=True)
        (sd/'a').write_bytes(b'a')
        save=sd/'slot1.a';save.write_bytes(b'seed')
        reject(m['preflight'],r,cxi,ident)
        save.unlink()
        m['preflight'](r,cxi,ident)
        pre=json.loads((r/m['PRE']).read_text())
        (r/'host.log').write_text(host+f"QA EXEC nonce={pre['nonce']} cxi_sha256={ident['cxi_sha256']}\n")
        (r/'exit').write_text('0\n')
        (r/m['GUEST']).write_text(header+route+'\nEXIT clean\n')
        m['check'](r,cxi,ident)
        (sd/'a').write_bytes(b'b')
        reject(m['check'],r,cxi,ident)
        (sd/'a').write_bytes(b'a')
        cxi.write_bytes(b'wrong executable')
        reject(m['check'],r,cxi,ident)
    finally:cxi.unlink()
print('Pass: route, miss/duplicate/seeded save/wrong launch/changed payload rejections (synthetic; not a game run)')
