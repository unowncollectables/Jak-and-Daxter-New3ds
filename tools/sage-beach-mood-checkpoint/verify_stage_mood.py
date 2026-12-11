"""Find the palette snapshot actually baked into the original staged terrain."""
from argparse import ArgumentParser
from pathlib import Path
from scipy.spatial import cKDTree
import numpy as np
from relight_original_walls import Background, decode
from read_fr3_mood import load_fr3


def exact_fraction(vertices, positions, uv, palette):
    if len(positions) != len(palette.ids) or len(positions) != len(uv):
        raise ValueError("position/UV/palette cardinality mismatch")
    query = cKDTree(np.column_stack((positions, uv)))
    distance, index = query.query(vertices[:, :5], k=1)
    hit = distance < .001
    which = index[hit]
    original = vertices[hit, 5:8]
    def score(k):
        candidate = palette.rgb(k)[which].astype("f4") / np.float32(255)
        return float(np.mean(np.max(abs(candidate-original), axis=1) < 1e-6))
    return int(sum(hit)), [score(k) for k in range(8)]


def main():
    p = ArgumentParser(description=__doc__)
    for k in ("glb", "fr3", "stage"):
        p.add_argument(k, type=Path)
    a = p.parse_args()
    full = Background(a.glb)
    name, terrain, _ = load_fr3(a.fr3)
    if name != "beach":
        raise ValueError("FR3 is not Beach")
    palette = terrain[0][0][1]
    _, v, ix, d = decode(a.stage.read_bytes())
    if len(d) != 74:
        raise ValueError("expected cliff stage with separate collector suffix")
    root, = [full.g["nodes"][i] for i in full.g["scenes"][0]["nodes"]
             if full.g["nodes"][i]["name"] == "beach-tfrag-normal"]
    p = set()
    for child in root["children"]:
        node = full.g["nodes"][child]
        if any(key in node for key in ("matrix", "scale", "translation", "rotation")):
            raise ValueError("original terrain accessor no longer in world coordinates")
        for prim in full.g["meshes"][node["mesh"]]["primitives"]:
            attrs = prim["attributes"]
            p.add(tuple(attrs[k] for k in ("POSITION","TEXCOORD_0","COLOR_0")))
    (p0, u0, c0), = p
    palette.bind_color(full.array(c0))
    vertices = v[np.unique(ix[d[2][0]:d[58][0]])]
    hits, scores = exact_fraction(vertices, full.array(p0), full.array(u0), palette)
    print("Original stage vertex anchors:", hits, "/", len(vertices))
    print("Exact RGB proportions for snapshots 0..7:", ", ".join(f"{x:.5f}" for x in scores))
    if hits < .95*len(vertices) or scores[4] < .98 or any(s > .03 for i,s in enumerate(scores) if i != 4):
        raise ValueError("original stage does not have the known same-mood baseline")


if __name__ == "__main__":
    main()
