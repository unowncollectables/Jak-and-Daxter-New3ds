import argparse
from importlib.util import module_from_spec, spec_from_file_location
from pathlib import Path
from struct import pack_into
import sys
import unittest

ap = argparse.ArgumentParser()
ap.add_argument('trusted_checkpoint', type=Path)
args, rest = ap.parse_known_args()
sys.argv[1:] = rest
for n in ('source-authored-misty-cinematics', 'tools/sage-native-eye-overlay-checkpoint'):
    sys.path.insert(0, str(args.trusted_checkpoint / n))
p = Path(__file__).resolve().with_name('runtime-packers') / 'pack-authored-opening-eye-tracks.py'
spec = spec_from_file_location('eye_str', p)
eye_str = module_from_spec(spec)
spec.loader.exec_module(eye_str)


class StockTiming(unittest.TestCase):
    def test_original_span_starts_and_counts(self):
        buf = bytearray(256)
        pack_into('<3f', buf, 32 + 16, .5, 119.0, 1.0)
        pack_into('<I', buf, 32 + 40, 128)
        pack_into('<I', buf, 128, 119)
        self.assertEqual(eye_str.track_header(buf, 32), (119, 119))

    def test_bad_pointer_and_fractional_timing(self):
        buf = bytearray(256)
        pack_into('<I', buf, 32 + 40, 258)
        with self.assertRaisesRegex(ValueError, 'timing pointer'):
            eye_str.track_header(buf, 32)
        pack_into('<I', buf, 32 + 40, 128)
        pack_into('<I', buf, 128, 119)
        pack_into('<3f', buf, 32 + 16, .5, 119.5, 1.0)
        with self.assertRaisesRegex(ValueError, 'artist-frame timing'):
            eye_str.track_header(buf, 32)

    def test_overlapping_original_segments_rejected(self):
        buf = bytearray(6144)
        pack_into('<II', buf, 0, 1, 1)
        pack_into('<II', buf, 256, 32, 32)
        part, offset, end = eye_str.original_chunk(buf, 0, 0, 2048)
        self.assertEqual((len(part), offset, end), (32, 2048, 2080))
        with self.assertRaisesRegex(ValueError, 'overlapping'):
            eye_str.original_chunk(buf, 1, offset, end)

    def test_overrun_chunk_rejected(self):
        buf = bytearray(6144)
        pack_into('<I', buf, 0, 2)
        pack_into('<I', buf, 256, 2049)
        with self.assertRaisesRegex(ValueError, 'original STR segment'):
            eye_str.original_chunk(buf, 0, 0, 2048)


if __name__ == '__main__':
    unittest.main()
