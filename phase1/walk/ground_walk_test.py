#!/usr/bin/env python3
"""Walk-mode ground gate (host), v2: a reference implementation of the
exact support/step/gravity/respawn rules the device walk mode ships
(walkGround in the branch main.c), run over the REAL village1 bundle
(builds/sdcard-b27 -- the B27 VIS bundle; the parser reads the J3DL
chunk section, the J3DV trailer after it is ignored).

Data facts this gate established (walk-mode-design.md SS2):
  * the bundle's draw flags are uniform (0x2605) -- no category info;
    water CANNOT be separated by flags. Sea level is y=0 (retail
    water-vol actors sit at y=0; sharkey's swim origin is y=0).
  * winding is inconsistent across categories (the farmer's field
    ground winds up, a yakow field winds down) -- walkable uses
    |normal.y|, exactly Lane A's probe convention.
  * the village's houses are ENTITIES (villagea-part) whose meshes
    are not in this bundle; the terrain has holes at their
    footprints. The grounded rule therefore treats "no support at
    the destination" as a WALL (blocked step), never a fall.

Device constants mirrored here:
  WALK_SLOPE_NY 0.50   walkable iff |normal.y| >= 0.50
  WALK_STEP_UP  0.55   support may be at most this above the feet
  WALK_SNAP     0.90   grounded follow: support within this below feet
  WALK_SEA_Y    0.0    village1 sea level; support below SEA_Y-1.0
                       while feet near the surface = deep water
  kill plane    y < -40 -> respawn

Build 30: the airborne landing rule is the SWEPT union (device
walkUpdate): endpoint test (B29) plus swept candidates at the
endpoint and frame-start XZ, queried with the frame-start
height. Walker.swept=False reproduces the B29 endpoint-only
rule for the case-4 discrimination run. Case 4 replays the B29
hardware trace's west-channel descent.
"""
import struct, sys, math
from collections import defaultdict

BUNDLE = "/home/hatch/workspace/jak-3ds-port/builds/sdcard-b30/jak3ds/village1-full-shrub-geo0.bin"

SLOPE_NY = 0.50
STEP_UP = 0.55
SNAP = 0.90
SEA_Y = 0.0
GRAV = -22.0

def parse_bundle(path):
    d = open(path, "rb").read()
    assert d[:4] == b"J3DL", d[:4]
    ver, ntex = struct.unpack_from("<II", d, 4)
    off = 12
    for _ in range(ntex):
        tb, = struct.unpack_from("<I", d, off + 6)
        off += 10 + tb
    nch, = struct.unpack_from("<I", d, off); off += 4
    tris = []
    nverts = 0
    for _ in range(nch):
        nv, ni, nd = struct.unpack_from("<III", d, off); off += 12
        v = struct.unpack_from("<%df" % (nv * 8), d, off); off += nv * 32
        idx = struct.unpack_from("<%dH" % ni, d, off); off += ni * 2
        draws = []
        for i in range(nd):
            istart, icount, tex, flags = struct.unpack_from("<IIiI", d, off + i * 16)
            draws.append((istart, icount))
        off += nd * 16
        P = [(v[i*8], v[i*8+1], v[i*8+2]) for i in range(nv)]
        nverts += nv
        for istart, icount in draws:
            for i in range(istart, istart + icount - 2, 3):
                a, b, c = P[idx[i]], P[idx[i+1]], P[idx[i+2]]
                ux, uy, uz = b[0]-a[0], b[1]-a[1], b[2]-a[2]
                vx, vy, vz = c[0]-a[0], c[1]-a[1], c[2]-a[2]
                ny = uz*vx - ux*vz
                L = math.sqrt((uy*vz-uz*vy)**2 + ny*ny + (ux*vy-uy*vx)**2)
                absny = abs(ny) / L if L > 0 else 0.0
                tris.append((a[0], a[1], a[2], b[0], b[1], b[2],
                             c[0], c[1], c[2], absny))
    return tris, nverts

def surf_y(t, x, z):
    ax, ay, az, bx, by, bz, cx, cy, cz = t[:9]
    den = (bz - cz) * (ax - cx) + (cx - bx) * (az - cz)
    if abs(den) < 1e-12:
        return None
    w1 = ((bz - cz) * (x - cx) + (cx - bx) * (z - cz)) / den
    w2 = ((cz - az) * (x - cx) + (ax - cx) * (z - cz)) / den
    w3 = 1.0 - w1 - w2
    if w1 < -1e-6 or w2 < -1e-6 or w3 < -1e-6:
        return None
    return w1 * ay + w2 * by + w3 * cy

def tri_absny(t):
    return t[9]  # precomputed at parse time

class Ground:
    def __init__(self, tris, cell=4.0):
        self.cell = cell
        self.g = defaultdict(list)
        for t in tris:
            xs = (t[0], t[3], t[6]); zs = (t[2], t[5], t[8])
            for gx in range(int(math.floor(min(xs)/cell)), int(math.floor(max(xs)/cell)) + 1):
                for gz in range(int(math.floor(min(zs)/cell)), int(math.floor(max(zs)/cell)) + 1):
                    self.g[(gx, gz)].append(t)
    def support(self, x, z, ref_y):
        """Highest walkable surface at (x,z) at or below ref_y+STEP_UP."""
        gx, gz = int(math.floor(x/self.cell)), int(math.floor(z/self.cell))
        best = None
        for dx in (-1, 0, 1):
            for dz in (-1, 0, 1):
                for t in self.g.get((gx+dx, gz+dz), ()):
                    if tri_absny(t) < SLOPE_NY:
                        continue
                    y = surf_y(t, x, z)
                    if y is None or y > ref_y + STEP_UP:
                        continue
                    if best is None or y > best:
                        best = y
        return best

class Walker:
    def __init__(self, g, sx, sz, ref_y=None):
        self.g = g
        s = g.support(sx, sz, 1e6 if ref_y is None else ref_y)
        assert s is not None, f"spawn ({sx},{sz}) has no support"
        self.x, self.y, self.z = sx, s, sz
        self.spawn = (sx, s, sz)
        self.vy = 0.0
        self.grounded = True
        self.respawns = []
        self.blocked = 0
        self.edge_falls = 0
        self.max_step = 0.0
        self.swept = True   # Build 30: False = B29 endpoint-only rule
        self.landings = []  # (surface, crossing delta, via)
    def respawn(self, why, t):
        self.respawns.append((why, round(t, 1), round(self.x, 1), round(self.z, 1)))
        self.x, self.y, self.z = self.spawn
        self.vy = 0.0
        self.grounded = True
    def _try(self, nx, nz):
        """Grounded step test: returns new ground Y or None (blocked)."""
        s = self.g.support(nx, nz, self.y)
        if s is None or s < self.y - SNAP:
            return None
        return s
    def step(self, dx, dz, dt, t):
        if self.grounded:
            s = self._try(self.x + dx, self.z + dz)
            if s is None and dx != 0.0:
                s = self._try(self.x + dx, self.z)
                if s is not None:
                    dz = 0.0
            if s is None and dz != 0.0:
                s = self._try(self.x, self.z + dz)
                if s is not None:
                    dx = 0.0
            if s is None:
                # fully blocked, or a real edge? An edge has support
                # BELOW within fall reach at the destination; a hole
                # (building footprint) has none nearby either. The
                # device rule: grounded steps NEVER leave support --
                # walking off a cliff starts by stepping onto its
                # slope (support within SNAP); a true vertical drop
                # is entered airborne only via jump. So: blocked.
                self.blocked += 1
                return
            self.max_step = max(self.max_step, abs(s - self.y))
            self.x += dx; self.z += dz; self.y = s
        else:
            px, py, pz = self.x, self.y, self.z
            self.x += dx; self.z += dz
            self.vy += GRAV * dt
            self.y += self.vy * dt
            if self.vy <= 0:
                # Build 30 swept landing (device walkUpdate):
                # the B29 endpoint test, plus -- when swept is
                # on -- the surfaces this frame's vertical
                # travel crossed, at the endpoint and the
                # frame-start XZ, queried at the frame-start
                # height.
                s_land = None
                via = ""
                se = self.g.support(self.x, self.z, self.y + SNAP)
                endpoint = se is not None and self.y <= se + 0.02
                if self.swept:
                    sc = self.g.support(self.x, self.z, py + SNAP)
                    if (sc is not None and sc <= py + 0.02
                            and self.y <= sc + 0.02):
                        s_land = sc
                        via = "endpoint" if endpoint else "swept"
                    if s_land is None and (px != self.x or pz != self.z):
                        sc = self.g.support(px, pz, py + SNAP)
                        if (sc is not None and sc <= py + 0.02
                                and self.y <= sc + 0.02):
                            s_land = sc
                            via = "swept-xz"
                if s_land is None and endpoint:
                    s_land = se
                    via = "endpoint"
                if s_land is not None:
                    self.landings.append((round(s_land, 2),
                                          round(s_land - self.y, 2), via))
                    self.y = s_land
                    self.grounded = True
                    self.vy = 0.0
        # hazards (checked at the resulting position)
        s = self.g.support(self.x, self.z, self.y)
        if s is not None and s < SEA_Y - 1.0 and self.y <= SEA_Y - 0.9:
            self.respawn("deep-water", t)
        elif self.y < -40.0:
            self.respawn("fell-out", t)

def walk_path(g, waypoints, speed=6.0, dt=1.0/30.0, label="",
              start_ref=None):
    wk = Walker(g, *waypoints[0], ref_y=start_ref)
    t = 0.0
    for (tx, tz) in waypoints[1:]:
        guard = 0
        b0 = wk.blocked
        while True:
            dx, dz = tx - wk.x, tz - wk.z
            dist = math.hypot(dx, dz)
            if dist < 0.05:
                break
            step = min(dist, speed * dt)
            wk.step(dx / dist * step, dz / dist * step, dt, t)
            t += dt
            guard += 1
            if guard > 30 * 300:
                print(f"  [{label}] TIMEOUT leg->({tx},{tz}) near "
                      f"({wk.x:.1f},{wk.y:.2f},{wk.z:.1f}) "
                      f"blocked_leg={wk.blocked - b0}")
                return wk
        print(f"    leg -> ({tx:7.1f},{tz:7.1f}) ok: at "
              f"({wk.x:.1f},{wk.y:.2f},{wk.z:.1f}) blocked_leg={wk.blocked - b0}")
    print(f"  [{label}] time={t:.1f}s respawns={len(wk.respawns)} "
          f"blocked_steps={wk.blocked} max_ground_step={wk.max_step:.3f} m "
          f"end=({wk.x:.1f},{wk.y:.2f},{wk.z:.1f})")
    for r in wk.respawns:
        print(f"    respawn: {r}")
    return wk

def main():
    tris, nv = parse_bundle(BUNDLE)
    print(f"bundle: {len(tris)} tris, {nv} verts")
    g = Ground(tris)

    print("\n1. SPAWN candidates:")
    cands = [
        ("east street (oracle side)", 50.0, 20.8),
        ("east plateau", 80.0, 17.0),
        ("street mid", 20.0, 0.0),
        ("south path", 0.0, -30.0),
        ("fields gate", -10.0, -45.0),
    ]
    for name, x, z in cands:
        s = g.support(x, z, 1e6)
        print(f"  {name:28s} ({x:6.1f},{z:6.1f}) support={s}")
    SPAWN = (0.0, -30.0)  # south path: support 1.849, open, flat

    print("\n2. PATH WALKS (device rules, run 6.0 m/s, routed):")
    walk_path(g, [SPAWN, (-4.16, -66.10), (25.40, -59.91), SPAWN],
              label="fields loop: spawn -> farmer -> yakow-9 -> spawn")
    walk_path(g, [SPAWN, (-30.0, -10.0), (-60.0, 10.0), (-58.90, 33.16)],
              label="spawn -> west slope -> explorer house")
    walk_path(g, [SPAWN, (-30.0, 30.0), (-60.0, 60.0), (-95.40, 111.38),
                  (-120.0, 160.0), (-134.47, 202.41)],
              label="spawn -> ropebridge hill -> Keira")
    walk_path(g, [(-134.47, 202.41), (-132.66, 213.47)],
              label="Keira -> Samos hut (start layer = Keira floor)",
              start_ref=34.141)

    print("\n3. HAZARD: shore probe, then walk into the sea")
    for zline in (100.86, 58.49):
        row = []
        for x in range(-20, -201, -20):
            s = g.support(float(x), zline, 1e6)
            row.append(f"x={x}:{s if s is None else round(s,1)}")
        print(f"  z={zline}: " + " ".join(row))
    wk = Walker(g, -40.0, 100.86)
    t = 0.0
    while t < 90.0 and not wk.respawns:
        wk.step(-6.0/30.0, 0.0, 1.0/30.0, t)
        t += 1.0/30.0
    print(f"  sea walk W from (-40,100.86): end=({wk.x:.1f},{wk.y:.2f},{wk.z:.1f}) "
          f"respawns={wk.respawns} blocked={wk.blocked}")

    print("\n5. BUILD 30 CASE 4: west-channel descent (B29 trace replay)")
    # B29 hardware trace (hardware-verdict-build5.md, Build 29):
    # an airborne descent off the west channel's bank crossed
    # the sampler's own reported support (-0.32) without landing
    # and fell to the respawn at (-48.8, -40.12, -9.0). Host
    # geometry check: the bank lip the device sampler read as
    # -0.32 reads -0.28 in this bundle at (-41.0, -17.0), and
    # west of the lip the corridor has NO walkable surface at
    # fall heights -- the crossing frame's endpoint XZ is
    # already past the lip, which is exactly the endpoint-only
    # rule's blind spot. The case therefore starts over the
    # lip at the trace's height (0.63), already falling
    # (vy=-8: ~1.5 m of fall behind it), on the trace's heading
    # (-3.6, +4.6) m/s. The B29 rule must fall out (respawn in
    # the trace's corridor); the swept rule must land on the
    # lip via the frame-start-XZ candidate.
    for swept in (False, True):
        wk = Walker(g, -41.0, -17.0)
        wk.x, wk.y, wk.z = -41.0, 0.63, -17.0
        wk.spawn = (-41.0, 0.63, -17.0)
        wk.grounded = False
        wk.vy = -8.0
        wk.swept = swept
        t = 0.0
        while t < 4.0 and not wk.grounded and not wk.respawns:
            wk.step(-3.6 / 30.0, 4.6 / 30.0, 1.0 / 30.0, t)
            t += 1.0 / 30.0
        print(f"  swept={swept}: grounded={wk.grounded} y={wk.y:.2f} "
              f"at=({wk.x:.1f},{wk.z:.1f}) landings={wk.landings} "
              f"respawns={wk.respawns}")

    print("\n4. HOLE GRID (4 m over the village core):")
    holes = land = 0
    for gx in range(-160, 121, 4):
        for gz in range(-121, 221, 4):
            if g.support(gx + 2.0, gz + 2.0, 1e6) is None:
                holes += 1
            else:
                land += 1
    print(f"  land={land} holes={holes} ({100.0*holes/(land+holes):.1f}% -- "
          f"building footprints + water + off-terrain)")

if __name__ == "__main__":
    main()
