#!/usr/bin/env python3
"""Pack the complete extracted original Geyser Rock background.

Uses original positions, UVs, texture images and static meshes (TFrag, TIE,
shrubs and far scenery). Spatial batches conservatively cull by whole-triangle
bounds at runtime. MERC actors and dynamic material/foliage effects are
separate from this static background and are not re-created here.
"""
from argparse import ArgumentParser
from collections import Counter, defaultdict
from hashlib import sha256
from pathlib import Path
from struct import pack, unpack_from

import numpy as np
from pack_village_sector import Background

LAYERS = {
    'training-tfrag-normal', 'training-tfrag-lowres',
    'training-tie-0', 'training-tie-1', 'training-shrub-0',
}
SECTOR = 64
SECTOR_BASE = np.array((-1504., 736.))
CULLABLE, SOLID, ORIGINAL_RGB_X2 = 0x20000000, 0x10000000, 0x04000000
FAR = (-1, -1)
# Original solid cliff/rock decals and rock props may reside in TIE,
# not just the terrain fragments. Leave foliage and small props alone.
ROCK_TEXTURES = frozenset(('tra-beachrock','vil1-medres-rock','v2-coral-rockbase','jng-smallrocks01'))
MAX_VERTS, MAX_INDICES, MAX_DRAWS = 60000, 360000, 128


def original_cells(bg):
    g = bg.g
    cells = defaultdict(lambda: defaultdict(list))
    count = Counter()
    for ri in g['scenes'][g.get('scene', 0)]['nodes']:
        root = g['nodes'][ri]
        layer = root['name']
        if layer not in LAYERS:
            raise ValueError(f'unexpected background root {layer}')
        count[layer] = 0
        terrain = layer == 'training-tfrag-normal'
        for ni in root['children']:
            node = g['nodes'][ni]
            if any(k in node for k in ('translation', 'rotation', 'scale', 'children')):
                raise ValueError('unsupported original transform or hierarchy')
            matrix = np.asarray(node.get('matrix', np.eye(4).ravel()), np.float32).reshape(4, 4).T
            if not np.allclose(matrix[3], (0, 0, 0, 1)):
                raise ValueError('unsupported projective geometry')
            for primitive in g['meshes'][node['mesh']]['primitives']:
                if primitive['mode'] != 4:
                    raise ValueError('unindexed triangle draw')
                attrs = primitive['attributes']
                xyz = bg.array(attrs['POSITION'])
                tri = bg.array(primitive['indices']).reshape(-1, 3)
                if not len(tri) or int(tri.max()) >= len(xyz):
                    raise ValueError('invalid authored indices')
                used, remap = np.unique(tri.reshape(-1), return_inverse=True)
                p = xyz[used] @ matrix[:3, :3].T + matrix[:3, 3]
                uv = bg.array(attrs['TEXCOORD_0'])[used]
                rgb = bg.array(attrs['COLOR_0'])[used, :3]
                material = g['materials'][primitive['material']]
                factor = np.asarray(material['pbrMetallicRoughness'].get('baseColorFactor',[1.,1.,1.,1.]),np.float32)
                doubled = np.all(factor[:3]==2.)
                if not doubled:
                    rgb = rgb * factor[:3]
                v = np.concatenate((p, uv, np.clip(rgb, 0, 1)), axis=1).astype('<f4')
                if not np.isfinite(v).all():
                    raise ValueError('invalid original coordinates')
                remap = remap.reshape(-1, 3)
                centroid = p[remap].mean(axis=1)[:, [0, 2]]
                tile = np.floor((centroid - SECTOR_BASE) / SECTOR).astype(np.int32)
                close = np.all((tile >= 0) & (tile < (9, 8)), axis=1)
                tile[~close] = FAR
                tex, mode, flags = bg.material(primitive['material'])
                flags |= ORIGINAL_RGB_X2 if doubled else 0
                if mode == 'MASK':
                    thresh = round(material.get('alphaCutoff', .5)*255)
                    if not 0 <= thresh <= 255:
                        raise ValueError('invalid authored alpha cutoff')
                    flags |= 4 | ((thresh-1) << 8) if thresh else 0
                elif mode == 'BLEND':
                    flags |= 3
                # Camera blockers must be near physical terrain. Alpha
                # foliage and decorative models do not alter collision.
                camera = mode != 'BLEND' and (terrain or
                           layer.startswith('training-tie') and material.get('name') in ROCK_TEXTURES)
                for tx, tz in np.unique(tile, axis=0):
                    loc = int(tx), int(tz)
                    group = remap[np.all(tile == loc, axis=1)]
                    if not len(group):
                        continue
                    flags2 = flags | CULLABLE | (SOLID if camera and loc != FAR else 0)
                    take, compact = np.unique(group.reshape(-1), return_inverse=True)
                    cells[loc][tex, flags2].append((v[take], compact.reshape(-1)))
                    count[layer] += len(group)
    if count.keys() != LAYERS or any(n == 0 for n in count.values()):
        raise ValueError('missing original geometry root')
    return cells, count


def make(bg, old, texture_cap, *, seed_layers_only=False):
    # Keep the authenticated dynamic sky/clouds and authentic pond from the
    # existing bundle; replace only the partial background chunks between.
    if old[:4] != b'J3DL':
        raise ValueError('expected authenticated Geyser Rock bundle')
    offset = 12
    num_tex = unpack_from('<I', old, 8)[0]
    old_tex = []
    for _ in range(num_tex):
        end = offset + 10 + unpack_from('<I', old, offset+6)[0]
        old_tex.append(old[offset:end])
        offset = end
    n = unpack_from('<I', old, offset)[0]
    offset += 4
    old_chunks = []
    for _ in range(n):
        nv, ni, nd = unpack_from('<III', old, offset)
        end = offset + 12 + 32*nv + 2*ni + 16*nd
        old_chunks.append(old[offset:end])
        offset = end
    assert offset == len(old)
    if len(old_chunks) != (2 if seed_layers_only else 7):
        raise ValueError("expected only the declared original layer layout")
    sky, lake = old_chunks[0], old_chunks[-1]
    assert unpack_from('<III', sky) == (84, 120, 3)
    assert unpack_from('<III', lake) == (1271, 4560, 1)

    tex_lookup, table = {}, []
    def texture_index(raw):
        if raw not in tex_lookup:
            tex_lookup[raw] = len(table)
            table.append(raw)
        return tex_lookup[raw]

    def preserve_chunk(raw):
        vv, ii, dd = unpack_from('<III',raw)
        sz = 12 + 32*vv + 2*ii
        out = bytearray(raw)
        for j in range(dd):
            k = sz + 16*j + 8
            tid = unpack_from('<i',raw,k)[0]
            if tid >= 0:
                out[k:k+4] = pack('<i',texture_index(old_tex[tid]))
        return bytes(out)

    sky, lake = preserve_chunk(sky), preserve_chunk(lake)
    cell, counts = original_cells(bg)
    imgs = {k[0] for c in cell.values() for k in c if k[0] >= 0}
    ids = {i: texture_index(bg.texture(i,texture_cap)) for i in sorted(imgs)}
    chunks = [sky]
    v_total = 0
    i_total = 0
    for coord in sorted(cell):
        vs, indices, draws = [], [], []
        v_count, i_count = 0, 0
        def flush():
            nonlocal v_count, i_count, v_total, i_total
            if v_count:
                assert v_count <= MAX_VERTS and i_count <= MAX_INDICES and len(draws) <= MAX_DRAWS
                chunks.append(pack('<III', v_count, i_count, len(draws)) + b''.join(vs + indices + draws))
                v_total += v_count
                i_total += i_count
                vs.clear(); indices.clear(); draws.clear()
                v_count = i_count = 0
        for (tid, flags), group in sorted(cell[coord].items(),key=lambda o: (o[0][1]&1, o[0])):
            # Preserve original material attributes while eliminating only
            # byte-identical duplicate vertices within the same draw.
            v = np.ascontiguousarray(np.concatenate([run[0] for run in group]))
            widths = np.cumsum([len(run[0]) for run in group])
            i = np.concatenate([run[1] + (widths[j-1] if j else 0) for j, run in enumerate(group)])
            unique, inverse = np.unique(v.view('V32').ravel(), return_inverse=True)
            i = inverse[i].ravel()
            v = unique.view('<f4').reshape(-1, 8)
            if len(v) > MAX_VERTS or len(i) > MAX_INDICES:
                raise ValueError(f'cell {coord} material exceeded GPU bounds; reduce batch extent')
            if (v_count+len(v) > MAX_VERTS or i_count+len(i) > MAX_INDICES or
                len(draws) == MAX_DRAWS):
                flush()
            vs.append(v.tobytes())
            indices.append((i+v_count).astype('<u2').tobytes())
            draws.append(pack('<IIiI', i_count, len(i), ids.get(tid,-1), flags))
            v_count += len(v)
            i_count += len(i)
        flush()
    counts_out = {'triangles_by_root':dict(counts),'static_vertices':v_total,
                  'static_triangles':i_total//3, 'chunk_count':len(chunks)+1,
                  'texture_count':len(table), 'texture_bytes':sum(len(t)-10 for t in table)}
    assert i_total == 3 * sum(counts.values()), counts_out
    if not 3 <= len(chunks)+1 <= 128 or not 0 < len(table) <= 256:
        raise ValueError(counts_out)
    print(counts_out)
    chunks.append(lake)
    return pack('<4sII', b'J3DL', 3, len(table)) + b''.join(table) + pack('<I',len(chunks)) + b''.join(chunks)


if __name__ == '__main__':
    p=ArgumentParser(description=__doc__)
    for name in ('original','existing','output'):
        p.add_argument(name,type=Path)
    p.add_argument('--texture-cap',type=int,default=2048,choices=(128,256,512,1024,2048))
    a=p.parse_args()
    data=make(Background(a.original), a.existing.read_bytes(), a.texture_cap)
    with a.output.open('xb') as out:
        out.write(data)
    print(len(data),sha256(data).hexdigest())
