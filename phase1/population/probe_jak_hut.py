import sys
sys.path.insert(0, '/home/hatch/workspace/jak-3ds-port/phase1/population')
from analyze import parse_bundle, build_grid, ground_probe, surfaces_at, BUNDLE

tris = parse_bundle(BUNDLE)
g, cell = build_grid(tris)

# Samos real spot and candidate Jak spots on the hut floor.
spots = [
    ("sage-23 (check)", -132.659, 213.468),
    ("jak candidate A: samos+(1.49,-0.15)", -132.659 + 1.49, 213.468 - 0.15),
    ("jak candidate B: samos+(2.20,+0.60)", -132.659 + 2.20, 213.468 + 0.60),
    ("jak candidate C: samos+(0.40,-1.60)", -132.659 + 0.40, 213.468 - 1.60),
    ("jak candidate D: samos+(-1.60,+0.90)", -132.659 - 1.60, 213.468 + 0.90),
]
for name, x, z in spots:
    gy, spread, n = ground_probe(g, cell, x, z)
    ss = surfaces_at(g, cell, x, z)
    ss = sorted(set(round(s, 3) for s in ss))
    print(f"{name:36s} ({x:9.3f},{z:9.3f}) ground={gy if gy is None else round(gy,3)} spread={spread:.3f} n={n} surfaces={ss}")
