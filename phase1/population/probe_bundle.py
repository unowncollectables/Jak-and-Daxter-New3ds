import struct, sys, math
def parse(path):
    d=open(path,'rb').read()
    assert d[:4]==b'J3DL'
    ver,ntex=struct.unpack_from('<II',d,4)
    off=12
    for t in range(ntex):
        w,h=struct.unpack_from('<HH',d,off); tb,=struct.unpack_from('<I',d,off+6); off+=10+tb
    nch,=struct.unpack_from('<I',d,off); off+=4
    verts=[]
    for c in range(nch):
        nv,ni,nd=struct.unpack_from('<III',d,off); off+=12
        v=struct.unpack_from('<%df'%(nv*8),d,off); off+=nv*32
        off+=ni*2+nd*16
        for i in range(nv):
            verts.append((v[i*8],v[i*8+1],v[i*8+2]))
    return verts
if __name__=='__main__':
    vs=parse(sys.argv[1])
    print("verts",len(vs))
    for ax in range(3):
        col=[v[ax] for v in vs]
        print("axis",ax,"min",min(col),"max",max(col),"centre",(min(col)+max(col))/2)
    # density near query points
    for q in [(32.6,-0.52,-19.2),(-132.66,46.20,213.47),(-134.47,34.16,202.41),(86.03,17.75,17.43),(-58.90,11.00,33.16),(-4.16,1.63,-66.10),(-221.19,0.0,58.49)]:
        near=[v for v in vs if abs(v[0]-q[0])<3 and abs(v[2]-q[2])<3]
        print("query",q,"verts within 3m xz:",len(near), "yrange", (min(v[1] for v in near), max(v[1] for v in near)) if near else None)
