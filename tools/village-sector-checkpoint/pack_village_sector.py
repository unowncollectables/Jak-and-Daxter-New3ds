"""Convert a read-only OpenGOAL background GLB into a bounded J3DL v3 sector.

Uses only original static triangles, UVs and texture images from the input.
This is not a collision generator and does not install or share any game data.
"""
from argparse import ArgumentParser
from base64 import b64decode
from collections import defaultdict
from hashlib import sha256
from io import BytesIO
import json
from pathlib import Path
from struct import pack, unpack_from

import numpy as np
from PIL import Image

DT = {5121: 'u1', 5123: '<u2', 5125: '<u4', 5126: '<f4'}
DIM = {'SCALAR': 1, 'VEC2': 2, 'VEC3': 3, 'VEC4': 4}

class Background:
    def __init__(self, p):
        b = p.read_bytes()
        magic, version, size, n, kind = unpack_from('<4sIII4s', b)
        assert (magic, version, size, kind) == (b'glTF', 2, len(b), b'JSON')
        m, kind = unpack_from('<I4s', b, 20+n)
        assert kind == b'BIN\0' and 28+n+m == len(b)
        self.g = json.loads(b[20:20+n])
        self.b = memoryview(b)[28+n:]
        self.cached = {}

    def array(self, i):
        if i not in self.cached:
            a = self.g['accessors'][i]
            v = self.g['bufferViews'][a['bufferView']]
            offset = a.get('byteOffset', 0)
            dt = np.dtype(DT[a['componentType']])
            unit = dt.itemsize
            dim = DIM[a['type']]
            stride = v.get('byteStride', unit*dim)
            count = a['count']
            assert not a.get('normalized') and 'sparse' not in a
            assert stride >= unit*dim and not v.get('buffer')
            assert count and offset+(count-1)*stride+unit*dim <= v['byteLength']
            base = v.get('byteOffset', 0)+offset
            self.cached[i] = np.ndarray((count, dim), dtype=dt, buffer=self.b,
                                        offset=base, strides=(stride, unit))
        return self.cached[i]

    def material(self, mid):
        m = self.g['materials'][mid]
        tex = m['pbrMetallicRoughness'].get('baseColorTexture')
        iid = self.g['textures'][tex['index']]['source'] if tex else -1
        mode = m.get('alphaMode','OPAQUE')
        assert mode in ('OPAQUE','MASK','BLEND')
        sampler = self.g['samplers'][self.g['textures'][tex['index']]['sampler']] if tex else {}
        u,v = sampler.get('wrapS',10497),sampler.get('wrapT',10497)
        assert u in (10497,33071) and v in (10497,33071)
        flags = (int(u==33071)<<16) | (int(v==33071)<<17)
        return iid,mode,flags

    def texture(self, iid, cap):
        src = self.g['images'][iid]
        head, data = src['uri'].split(',', 1)
        assert head == 'data:image/png;base64'
        image = Image.open(BytesIO(b64decode(data, validate=True))).convert('RGBA')
        assert all(0 < k <= 2048 and k & (k-1)==0 for k in image.size)
        # The hardware preview limits texture allocation. Keep the same proportions,
        # colors, and transparency; do not replace materials with generated images.
        w,h = image.size
        while max(w,h)>cap: w,h = w//2,h//2
        w,h=max(w,8),max(h,8)
        image = image.resize((w,h), Image.Resampling.BOX)
        p=np.asarray(image,dtype=np.uint8).copy()
        # The preview loader accepts only GPU_RGBA8 (format 4). Its existing
        # assets use ABGR bytes, top-down Morton tiles, and 2x PS2 alpha.
        p[:,:,3]=np.minimum(p[:,:,3].astype(np.uint16)*2,255)
        y,x=np.indices((h,w))
        tile=((x>>3)+(y>>3)*(w>>3))*64
        for j in range(3):
            tile+=((x>>j)&1)<<(2*j)
            tile+=((y>>j)&1)<<(2*j+1)
        out=np.empty((w*h,4),dtype=np.uint8)
        out[tile.ravel()]=p[:,:,::-1].reshape(-1,4)
        return pack('<HHBBI',w,h,4,0,out.nbytes)+out.tobytes()

def meshes(bg, roots, bounds):
    groups=defaultdict(list)
    counts=defaultdict(int)
    low, high = bounds
    for root in bg.g['scenes'][bg.g.get('scene',0)]['nodes']:
        r = bg.g['nodes'][root]
        layer=r['name'].split('village1-',1)[-1]
        if layer not in roots: continue
        for ni in r['children']:
            node=bg.g['nodes'][ni]
            if node.get("name", "").startswith("wind-group-"): continue
            assert not any(k in node for k in ('translation','rotation','scale','children'))
            mat=np.asarray(node.get('matrix',np.eye(4).ravel()), dtype=np.float32).reshape(4,4).T
            assert np.allclose(mat[3],(0,0,0,1))
            for prim in bg.g['meshes'][node['mesh']]['primitives']:
                assert prim['mode']==4
                a=prim['attributes']
                p=bg.array(a['POSITION'])
                p=p @ mat[:3,:3].T + mat[:3,3]
                tri=bg.array(prim['indices']).reshape(-1,3)
                assert int(tri.max()) < len(p)
                xyz=p[tri]
                inside=np.all((xyz.max(axis=1)>=low)&(xyz.min(axis=1)<=high),axis=1)
                tri = tri[inside]
                if len(tri)==0: continue
                k, inv=np.unique(tri, return_inverse=True)
                uv = bg.array(a['TEXCOORD_0'])[k]
                light=bg.array(a['COLOR_0'])[k,:3]
                v=np.concatenate((p[k],uv,np.clip(light,0,1)),axis=1).astype('<f4')
                assert np.isfinite(v).all() and np.max(abs(v[:,:3])) < 100000
                key=bg.material(prim['material'])
                groups[key].append((v, inv.reshape(-1)))
                counts[layer]+=len(tri)
    return groups,counts

def export(bg, groups, cap):
    keys=sorted(groups,key=lambda k: (k[1]=='BLEND',k[1]=='MASK',k[0],k[2]))
    images=sorted({k[0] for k in keys if k[0]>=0})
    nums={k:i for i,k in enumerate(images)}
    textures=[bg.texture(k,cap) for k in images]
    assert 0<len(textures)<=64 and sum(len(t)-10 for t in textures)<=4*1024*1024
    chunks=[]
    verts=[]; ids=[]; ds=[]; nv=ni=0
    def flush():
        nonlocal verts,ids,ds,nv,ni
        if nv:
            assert nv<=60000 and ni<=360000 and 0<len(ds)<=128
            chunks.append(pack('<III',nv,ni,len(ds))+b''.join(verts+ids+ds))
        verts=[]; ids=[]; ds=[]; nv=ni=0
    total=0
    for key in keys:
        for vv,ii in groups[key]:
            assert len(vv)<60000 and len(ii)%3==0
            if nv+len(vv)>60000: flush()
            run = ii+nv
            assert run.max()<60000
            verts.append(vv.tobytes())
            ids.append(run.astype('<u2').tobytes())
            flags=key[2]
            tex=nums.get(key[0],-1)
            if ds and unpack_from('<iI',ds[-1],8)==(tex,flags):
                off,count=unpack_from('<II', ds.pop())
                ds.append(pack('<IIiI',off,count+len(ii),tex,flags))
            else:
                ds.append(pack('<IIiI',ni,len(ii),tex,flags))
            nv+=len(vv); ni+=len(ii)
            total+=len(ii)//3
    flush()
    assert len(chunks)==1 and total
    return pack('<4sII',b'J3DL',3,len(textures))+b''.join(textures)+pack('<I',len(chunks))+b''.join(chunks)

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument('glb',type=Path)
    p.add_argument('out',type=Path)
    p.add_argument('--x',nargs=2,type=float,default=(-187,-70))
    p.add_argument('--y',nargs=2,type=float,default=(-12,91))
    p.add_argument('--z',nargs=2,type=float,default=(129,234))
    p.add_argument('--texture-cap',type=int,default=128,choices=(64,128,256))
    p.add_argument('--roots',nargs='+',default=['tfrag-normal','tfrag-dirt','tie-0','tie-1','tie-2','shrub-0'])
    a=p.parse_args()
    bounds=np.asarray([a.x,a.y,a.z]).T
    assert np.all(bounds[0]<bounds[1])
    b=Background(a.glb)
    groups,cnt=meshes(b,set(a.roots),bounds)
    asset=export(b,groups,a.texture_cap)
    with a.out.open('xb') as f:f.write(asset)
    print('Original indexed triangles per layer:',dict(cnt))
    print('Sector footprint, texture keys, bytes, SHA-256:',bounds.tolist(),len(groups),len(asset),sha256(asset).hexdigest())

if __name__=='__main__':main()
