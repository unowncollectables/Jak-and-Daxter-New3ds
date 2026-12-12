"""Verify the actual original typed object before and after normal input."""
from argparse import ArgumentParser
from pathlib import Path
from struct import unpack
import math
import re

from build_boundary_boot_witness import typed_original_fixture


def check(log, template_source, expect_active=False):
    data = unpack("<17I", typed_original_fixture(template_source))
    rows = re.findall(
        r"^QA BOUNDARY OBJECT frame=(\d+) tag=([0-9a-f]+) obj=([0-9a-f]+) nfg=([0-9a-f]+) "
        r"top=([0-9a-f]+) bottom=([0-9a-f]+) tri=([0-9a-f]+) next=([0-9a-f]+) "
        r"f=([0-9a-f,]+) b=([0-9a-f,]+) points=([0-9a-f/,]+),$", log, re.M)
    assert len(rows) >= 2, "No native object read back"
    frames, objects = set(), set()
    for row in rows:
        frame, tag, ptr, size, top, bottom, tri, nxt, fwd, bwd, points = row
        frames.add(int(frame))
        objects.add(ptr)
        assert int(tag,16) == 0x12bf50
        assert int(size,16) == data[0] << 16 | 4
        assert int(top,16) == data[1] and int(bottom,16) == data[2]
        assert int(tri,16) == (1 if expect_active else 0)
        assert int(nxt,16) == 0x1000
        assert tuple(int(x,16) for x in fwd.split(",")) == data[3:6]
        assert tuple(int(x,16) for x in bwd.split(",")) == data[6:9]
        for i, point in enumerate(points.split(",")):
            x, z, idx = (int(v,16) for v in point.split("/"))
            assert (x,z) == data[9+i*2:11+i*2] and idx >> 24 == i
    positions = re.findall(r"^QA BEACH .*? name=2d98 xyz=([-0-9.]+),([-0-9.]+),([-0-9.]+) draw=57968\b", log, re.M)
    x0, _, z0 = map(float, positions[0])
    x1, _, z1 = map(float, positions[-1])
    assert math.hypot(x1-x0, z1-z0) > 0.5
    assert len(frames) >= 2 and len(objects) == 1, "Object did not persist"
    return math.hypot(x1-x0, z1-z0)


if __name__ == "__main__":
    a = ArgumentParser(description=__doc__)
    a.add_argument("lane", type=Path)
    a.add_argument("original_template_source", type=Path)
    a.add_argument("--expect-active", action="store_true")
    opts = a.parse_args()
    assert (opts.lane/"exit.txt").read_text().strip() == "0 0"
    distance = check((opts.lane/"emulator.log").read_text(errors="replace"),
                     opts.original_template_source.read_text(), opts.expect_active)
    print(f"Original boundary object persisted across {distance:.3f} m of normal Sandover movement.")
