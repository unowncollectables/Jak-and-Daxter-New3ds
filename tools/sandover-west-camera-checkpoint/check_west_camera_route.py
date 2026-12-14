"""Qualify the adjusted native view ray using original private collision triangles."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
import re
import numpy as np
from compare_village_floor import read_obj,ray

def main():
    ap=ArgumentParser(description=__doc__)
    ap.add_argument('lane',type=Path)
    ap.add_argument('collision',type=Path)
    a=ap.parse_args()
    assert sha256(a.collision.read_bytes()).hexdigest()=='7128602ba6dc316fb90c5514196191c8ff461c89efdc9097fa9ff719712c1e2b'
    assert (a.lane/'exit.txt').read_text().strip()=='0 0'
    s=(a.lane/'emulator.log').read_text()
    t=(a.lane/'result.log').read_text()
    def v(s):return np.array([float(k) for k in s.split(',')])
    old={int(f):(v(e),v(t)) for f,e,t in re.findall(r'^QA VILLAGE BASIS frame=(\d+) eye=([0-9.,-]+) focus=([0-9.,-]+)$',s,re.M)}
    new={int(f):(v(e),int(alt)) for f,e,alt in re.findall(r'^QA VILLAGE FRAMING frame=(\d+) actual=([0-9.,-]+) adjusted=(\d+)$',s,re.M)}
    assert old and old.keys()==new.keys()
    assert any((alt==0 and np.array_equal(actual,orig)) for k,(actual,alt) in new.items() for orig,_ in [old[k]])
    g=read_obj(a.collision)
    p=g[:,0];u=g[:,1]-p;v2=g[:,2]-p
    def hits(eye,focus):
        dr=focus-eye;q=np.cross(dr,v2);det=(q*u).sum(1);m=abs(det)>1e-8
        det=det[m];st=eye-p[m];rr=np.cross(st,u[m])
        U=(st*q[m]).sum(1)/det;V=(rr*dr).sum(1)/det;T=(v2[m]*rr).sum(1)/det
        return np.count_nonzero((U>=0)&(V>=0)&(U+V<=1)&(T>.01)&(T<.97))
    reached=re.search(r'^WEST ROUTE final settled capture=(\d+) XYZ=\(([^)]+)\)$',t,re.M)
    assert reached
    final=int(reached[1])+1
    pos=v(reached[2])
    ref=(-164.013623,42.355542,209.561792)
    delta=np.linalg.norm(pos-ref)
    z=ray(g,*pos)
    assert delta<1.6 and z and abs(pos[1]-z[0])<.12,(delta,z,pos)
    assert final in old and final in new and new[final][1]==1
    good=0
    for f,(eye,focus) in old.items():
        e,alt=new[f]
        if not alt: continue
        old_arm=np.linalg.norm(eye-focus)
        arm=np.linalg.norm(e-focus)
        assert arm<=old_arm+.00002 and arm>=5.99995
        assert np.linalg.norm(np.cross(e-focus,eye-focus))/(arm*old_arm)<.00001
        h0,h1=hits(eye,focus),hits(e,focus)
        if h0 and h1==0:good+=1
        print(f, 'eye arm',round(old_arm,3),'->',round(arm,3),'original collision panels',h0,'->',h1)
    orig,focus=old[final]
    actual,alt=new[final]
    assert good>0 and hits(actual,focus)==0
    print('Matched final world pose distance (m):',round(float(delta),4),'original floor delta (m):',round(float(pos[1]-z[0]),4))
    print('Settled view distance change',round(float(np.linalg.norm(orig-focus)),4),'->',round(float(np.linalg.norm(actual-focus)),4))
    print('Original occlusion panels removed from test sightline, collision mesh unedited:',hits(orig,focus),'->',hits(actual,focus))

if __name__=='__main__':main()
