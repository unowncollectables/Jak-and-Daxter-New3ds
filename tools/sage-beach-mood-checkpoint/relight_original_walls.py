"""Match the restored cliffs to the original Beach sector's baked mood snapshot.

Verify both against OpenGOAL v0.3.6's original palette data. Private assets
remain caller inputs/outputs; this file does not contain a color table.
"""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
import sys

import numpy as np

HERE = Path(__file__).resolve().parent
for path in (HERE.parent/"wall-recovery", HERE.parent/"sage-beach-wall-checkpoint", HERE.parent/"sage-beach-wall"):
    if (path/"append_original_walls.py").is_file():
        sys.path.insert(0, str(path))
        break
from append_original_walls import Background, GLB_SHA, decode, merge
from read_fr3_mood import load_fr3


class MatchingMoodBackground(Background):
    def __init__(self, path, source_palette, snapshot):
        super().__init__(path)
        self.replacement = {}
        root, = [self.g["nodes"][i] for i in self.g["scenes"][0]["nodes"]
                 if self.g["nodes"][i]["name"] == "beach-tie-0"]
        for i in root["children"]:
            node = self.g["nodes"][i]
            if "mesh" not in node or not node["name"].lower().startswith(("wall","cliff","boulder")):
                continue
            for prim in self.g["meshes"][node["mesh"]]["primitives"]:
                idx = prim["attributes"]["COLOR_0"]
                if idx not in self.replacement:
                    color = super().array(idx)
                    source_palette.bind_color(color)
                    recolored = color.copy()
                    recolored[:, :3] = source_palette.rgb(snapshot).astype("f4") / np.float32(255)
                    self.replacement[idx] = recolored
        if not self.replacement:
            raise ValueError("original Beach wall color accessor missing")

    def array(self, i):
        if i in self.replacement:
            return self.replacement[i]
        return super().array(i)


def assert_exact_noncolor(old, changed):
    t, v, i, d = decode(old)
    t2, v2, i2, d2 = decode(changed)
    if not (t == t2 and d == d2 and i.tobytes() == i2.tobytes() and
            v[:, :5].tobytes() == v2[:, :5].tobytes()):
        raise ValueError("wall relight changed material, geometry, draw order or UV")
    walls = np.unique(i[d[58][0]:d[64][0]])
    affected = np.flatnonzero(np.any(v[:, 5:] != v2[:, 5:], axis=1))
    if not len(affected) or not np.isin(affected, walls).all():
        raise ValueError("non-wall color difference or no wall color difference")
    return len(affected)


def main():
    p = ArgumentParser(description=__doc__)
    for name in ("collector_stage", "cliff_baseline", "glb", "fr3", "output"):
        p.add_argument(name, type=Path)
    p.add_argument("--snapshot", type=int, choices=range(8), required=True)
    a = p.parse_args()
    if sha256(a.glb.read_bytes()).hexdigest() != GLB_SHA:
        raise ValueError("not the verified original Beach background export")
    name, _, ties = load_fr3(a.fr3)
    if name != "beach":
        raise ValueError("FR3 is not Beach")
    source = a.collector_stage.read_bytes()
    baseline = a.cliff_baseline.read_bytes()
    if merge(source, Background(a.glb))[0] != baseline:
        raise ValueError("unchanged export does not match the verified cliff build")
    matching = MatchingMoodBackground(a.glb, ties[0][0], a.snapshot)
    out, *_ = merge(source, matching)
    recolored = assert_exact_noncolor(baseline, out)
    with a.output.open("xb") as f:
        f.write(out)
    print("Original wall palette", a.snapshot, "changed", recolored,
          "RGB rows; geometry/materials/UV/order unchanged;", sha256(out).hexdigest())


if __name__ == "__main__":
    main()
