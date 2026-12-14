#!/usr/bin/env python3
"""Check the scoped source rewrite plus fixtures exposing the wrong lane."""
import runpy
import struct
import sys
import unittest
from pathlib import Path

P = Path(__file__).resolve().parent
patch = runpy.run_path(str(P / 'repair-native-bsp-plane-lane.py'))['patch']

def arm_word(number):
    return struct.unpack('<I', struct.pack('<f', number))[0]

def f32(number):
    return struct.unpack('<f', struct.pack('<f', number))[0]

def stock_branch(camera, plane):
    x, y, z, w = plane
    px, py, pz = camera
    sign_test = f32(f32(f32(f32(y * py) + f32(x * px)) + f32(z * pz)) - w)
    return ('front', 'back')[bool(arm_word(sign_test) >> 31)]

class NativeBspPlaneTests(unittest.TestCase):
    def test_y_and_z_cross_the_original_split_with_constant_x(self):
        self.assertEqual(stock_branch((12, 2, 0), (0, 1, 0, 0)), 'front')
        self.assertEqual(stock_branch((12, -2, 0), (0, 1, 0, 0)), 'back')
        self.assertEqual(stock_branch((12, 0, 19), (0, 0, 1, 20)), 'back')
        self.assertEqual(stock_branch((12, 0, 20), (0, 0, 1, 20)), 'front')
        self.assertEqual(stock_branch((12, 0, 21), (0, 0, 1, 20)), 'front')

    def test_old_x_lane_cannot_see_non_x_axis_boundary(self):
        for point, plane in [((12, -2, 0), (0, 1, 0, 0)),
                             ((12, 0, 19), (0, 0, 1, 20)),
                             ((12, 0, 999), (1, 0, 0, 15))]:
            self.assertEqual(stock_branch(point, plane), 'back')
            self.assertEqual(arm_word(point[0] * plane[0]) >> 31, 0)

    def test_x_y_z_and_plane_offset_contribute(self):
        self.assertEqual(stock_branch((9, -8, 1), (1, 1, 1, 3)), 'back')
        self.assertEqual(stock_branch((9, -8, 1), (1, 1, 1, 2)), 'front')
        self.assertEqual(stock_branch((-9, 8, 1), (1, 1, 1, -1)), 'front')

    def test_rewrite_touches_one_instruction_and_is_strict(self):
        original = BASE_SOURCE.read_text()
        result = patch(original)
        self.assertEqual(len(original), len(result))
        self.assertEqual(sum(a != b for a, b in zip(original, result)), 1)
        offset = original.index('\tvmov r3, s8\n', original.index('\ngkfn_bsp_camera_asm:\n'))
        self.assertEqual(result[offset:offset+len('\tvmov r3, s8\n')], '\tvmov r3, s9\n')
        with self.assertRaises(ValueError):
            patch(result)
        with self.assertRaises(ValueError):
            patch(original.replace('.Lgk1084_35:', '.Lgk1084_modified:'))

    def test_identical_3dsx_layout_when_builds_are_supplied(self):
        if not TESTED_BUILD_PAIR:
            self.skipTest('Optional stock and corrected 3DSX files not supplied')
        original, fixed = (p.read_bytes() for p in TESTED_BUILD_PAIR)
        self.assertEqual(len(original), len(fixed))
        changed = [(i, a, b) for i, (a, b) in enumerate(zip(original, fixed)) if a != b]
        self.assertEqual(len(changed), 1, changed[:10])
        i, a, b = changed[0]
        self.assertEqual((a,b), (0x10,0x90))
        self.assertEqual(original[i:i+4], bytes.fromhex('103a14ee'))
        self.assertEqual(fixed[i:i+4], bytes.fromhex('903a14ee'))

if __name__ == '__main__':
    if len(sys.argv) not in (2,4):
        raise SystemExit('usage: test-native-bsp-plane-lane.py original.s [stock.3dsx corrected.3dsx]')
    BASE_SOURCE = Path(sys.argv[1])
    TESTED_BUILD_PAIR = tuple(map(Path, sys.argv[2:]))
    unittest.main(argv=[sys.argv[0]])
