"""Private Scene E water-geometry preflight, not a shipping renderer.

Replace only explicitly selected occupied coarse-ocean cells with original
3 m lattice geometry sampled from the authored wave field at a given phase.
The existing coarse mask and far water remain unchanged. Interpolate the
same original coarse colors along the same diagonal. The bounded transition
back to the existing flat preview is 3DS-specific, not claimed as PS2
water shading, reflection, or gameplay. No original data is embedded here.
"""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack
import sys

import numpy as np

HERE = Path(__file__).resolve().parent
for folder in (HERE.parent, HERE.parent/"sage-native-beach-layers-checkpoint",
               HERE.parent/"sage-native-beach-layers"):
    if (folder/"merge_scene_e_beach_layers.py").is_file():
        sys.path.insert(0, str(folder))
        break
from merge_scene_e_beach_layers import decode
for folder in (HERE.parent/"wave-preflight", HERE.parent/"sage-ocean-waves-checkpoint",
               HERE.parent/"sage-ocean-waves"):
    if (folder/"decode_original_ocean_waves.py").is_file():
        sys.path.insert(0, str(folder))
        break
from decode_original_ocean_waves import grid

STAGE_SHA = "84465c2fc130c89c156a12488f535e09392006ea57d91affb24f189a8aa20a0d"
WAVE_SHA = "2484e2ad9e28332c7662f357cc9228277b153244bad5ee76ffac335784e01257"
ORIGIN = (-2304, -2304)
CELL, STEP, SIDE = 96, 3, 32
# Each cell is verified against the actual coarse ocean polygons.
# x=-96,z=-192 is not occupied in original mask and is deliberately excluded.
NEAR = ((-192,-192),(-192,-96),(-96,-96))


def sample(height, xz, origin):
    """Original bilinear torus in ocean-get-height, units converted to metres."""
    uv = (np.asarray(xz, dtype=np.float32) - np.asarray(origin, dtype=np.float32)) / np.float32(STEP)
    if height.shape != (SIDE,SIDE) or uv.shape[-1] != 2 or (uv < 0).any():
        raise ValueError("outside original ocean coordinate domain")
    ij = uv.astype(np.int64)
    f = uv-ij.astype(np.float32)
    i, j = (ij & (SIDE-1)).T
    k, l = ((ij+1) & (SIDE-1)).T
    s,t = f.T
    return (height[j,i]*(1-s)+height[j,k]*s)*(1-t)+(height[l,i]*(1-s)+height[l,k]*s)*t


def mesh(verts, inds, waves, tick, origin=ORIGIN, cells=NEAR, *, bindings=False):
    if not cells or len(set(cells)) != len(cells) or any(
        (x-origin[0])%CELL or (z-origin[1])%CELL for x,z in cells
    ):
        raise ValueError("non-original ocean cell origin")
    # Preserve each pair's original topology/diagonal in subcell shading.
    triangles = np.asarray(inds).reshape(-1,3)
    patch = verts[triangles]
    xz = patch[:,:,[0,2]]
    remove = np.zeros(len(triangles), bool)
    xyz = xz.min(axis=1)
    xyh = xz.max(axis=1)
    field = grid(waves, tick)
    selected = set(cells)
    positions = {}
    new, indices, weights = [], [], []
    for x,z in cells:
        pair = (xyz[:,0]==x) & (xyz[:,1]==z) & (xyh[:,0]==x+CELL) & (xyh[:,1]==z+CELL)
        if pair.sum() != 2 or any(verts[triangles[pair],1].ravel()):
            raise ValueError(f"original flat ocean mask does not contain whole cell {(x,z)}")
        remove |= pair
        points = {}
        for row in patch[pair].reshape(-1,8):
            pos = tuple(row[[0,2]].astype(int))
            if pos in points and not np.array_equal(points[pos], row):
                raise ValueError("inconsistent color/material at coarse cell corner")
            points[pos] = row
        corners = np.array([points[(x,z)], points[(x+CELL,z)], points[(x,z+CELL)],
                            points[(x+CELL,z+CELL)]])
        a,b = np.meshgrid(np.arange(SIDE+1,dtype=np.float32), np.arange(SIDE+1,dtype=np.float32))
        ss,tt = a.ravel()/SIDE,b.ravel()/SIDE
        half = ss+tt
        values = np.where(
            (half <= 1)[:,None],
            corners[0]*(1-half[:,None])+corners[1]*ss[:,None]+corners[2]*tt[:,None],
            corners[3]*(half[:,None]-1)+corners[1]*(1-tt[:,None])+corners[2]*(1-ss[:,None]))
        values[:,0] = x + ss*CELL
        values[:,2] = z + tt*CELL
        attenuation = np.ones(len(values), dtype=np.float32)
        for ax,az,distance in ((-1,0,ss),(1,0,1-ss),(0,-1,tt),(0,1,1-tt)):
            if (x+ax*CELL,z+az*CELL) not in selected:
                # Smooth fallback over eight samples on unrefined/open edges.
                q = np.clip(distance * 4, 0, 1)
                attenuation = np.minimum(attenuation, q*q*(3-2*q))
        values[:,1] = sample(field, values[:,[0,2]], origin)*attenuation
        local = np.empty(len(values), dtype=np.int32)
        for j,v in enumerate(values):
            key = tuple(v[[0,2]].astype(int))
            # At the missing cell's concave corner another tile can constrain
            # the same position to the static mesh. Use the lowest edge weight.
            if key not in positions:
                positions[key] = len(new)
                new.append(v.copy())
                weights.append(attenuation[j])
            else:
                n = new[positions[key]]
                if not np.allclose(n[[0,2,3,4,5,6,7]],v[[0,2,3,4,5,6,7]],atol=1e-7):
                    raise ValueError("surface attribute mismatch at shared original vertex")
                if attenuation[j] < weights[positions[key]]:
                    n[1] = v[1]
                    weights[positions[key]] = attenuation[j]
            local[j] = positions[key]
        local = local.reshape(SIDE+1,SIDE+1)
        i0,i1,i2,i3 = local[:-1,:-1],local[:-1,1:],local[1:,:-1],local[1:,1:]
        indices.append(np.stack((i0,i2,i1,i3,i1,i2),axis=-1).reshape(-1))
    surface = np.asarray(new, dtype="<f4")
    result = (triangles[~remove].ravel(), surface, np.concatenate(indices))
    if not bindings:
        return result
    txz = ((surface[:,[0,2]].astype(int)-np.array(origin))//STEP) & (SIDE-1)
    return (*result, (txz[:,1]*SIDE+txz[:,0]).astype("<u2"), np.asarray(weights,dtype="<f4"))


def bake(stage, waves, tick, *, bindings=False):
    if sha256(stage).hexdigest() != STAGE_SHA or sha256(waves).hexdigest() != WAVE_SHA:
        raise ValueError("invalid private source or untested stage variant")
    tx,v,ids,draw = decode(stage)
    begin,count,mat,flags = draw[1]
    if (begin,count,mat,flags) != (12,12012,-1,0) or len(draw)!=74:
        raise ValueError("input ocean is not the verified original mid fallback")
    finish = begin+count
    far, water, iw, samples, weights = mesh(v, ids[begin:finish], waves, tick, bindings=True)
    nv = len(v)+len(water)
    shift = len(far)+len(iw)-count
    if nv>60000 or len(ids)+shift>360000:
        raise ValueError("preview render budget exceeded")
    index = np.concatenate((ids[:begin],far,(iw+len(v)).astype("<u2"),ids[finish:]))
    rt = draw[:1]+[(begin,count+shift,mat,flags)]+[(a+shift,n,t,f) for a,n,t,f in draw[2:]]
    out = pack("<4sII",b"J3DL",3,len(tx))+b"".join(tx)+pack("<4I",1,nv,len(index),len(rt))
    out += v.tobytes()+water.tobytes()+index.tobytes()+b"".join(pack("<IIiI",*r) for r in rt)
    ot,ov,oi,od = decode(out)
    if not (ot==tx and od[:1]==draw[:1] and
            ov[:len(v)].tobytes()==v.tobytes() and oi[:begin].tobytes()==ids[:begin].tobytes() and
            oi[finish+shift:].tobytes()==ids[finish:].tobytes()):
        raise ValueError("wave preflight changed non-ocean byte ranges")
    if bindings:
        # Separate aligned private payload, never append data to the strict J3DL.
        assert len(samples)%2 == 1 and len(samples) == len(weights) == len(water)
        sidecar = (pack('<4sIII', b'J3WB', 1, len(v), len(water))
                   + samples.tobytes() + b'\0\0' + weights.tobytes())
        return out, water, sidecar
    return out, water


if __name__ == "__main__":
    p = ArgumentParser(description=__doc__)
    for s in ("stage","wave_table","output"):
        p.add_argument(s,type=Path)
    p.add_argument("--tick",type=int,required=True)
    p.add_argument("--private-bindings", type=Path)
    a=p.parse_args()
    out,water,*sidecar=bake(a.stage.read_bytes(),a.wave_table.read_bytes(),a.tick,
                            bindings=bool(a.private_bindings))
    with a.output.open("xb") as f:
        f.write(out)
    if sidecar:
        with a.private_bindings.open("xb") as f:
            f.write(sidecar[0])
    print("Original ocean samples (private preflight)",len(water),
          float(water[:,1].min()),float(water[:,1].max()),sha256(out).hexdigest())
