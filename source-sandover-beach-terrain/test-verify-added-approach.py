"""ROM-free tests of the approach pack's compatibility checks."""
import importlib.util
from pathlib import Path
from struct import pack
import unittest

spec=importlib.util.spec_from_file_location('checker',Path(__file__).with_name('verify-added-approach.py'))
check=importlib.util.module_from_spec(spec)
spec.loader.exec_module(check)

def fixture(chunks,invalid=False):
    raw=pack('<4sII',b'J3DL',3,1)+pack('<HHBBI',8,8,4,0,256)+bytes(256)+pack('<I',len(chunks))
    for pos in chunks:
        raw+=pack('<III',3,3,1)
        raw+=pack('<24f',pos,0,0,0,0,1,1,1,0,0,1,0,0,1,1,1,0,1,1,0,0,1,1,1)
        raw+=pack('<3H',0,1,3 if invalid else 2)+pack('<IIiI',0,3,0,0)
    return raw

class SourceCompatibility(unittest.TestCase):
    def test_unchanged_base_and_valid_supplement(self):
        self.assertEqual(check.verify(fixture([0]),fixture([0,1]))['extra_triangles'],1)
    def test_replacement_of_original_vertex_is_rejected(self):
        with self.assertRaisesRegex(ValueError,'scene was changed'):
            check.verify(fixture([0]),fixture([2,1]))
    def test_missing_supplement_is_rejected(self):
        with self.assertRaisesRegex(ValueError,'no supplemental scenery'):
            check.verify(fixture([0]),fixture([0]))
    def test_bounded_vertex_references(self):
        with self.assertRaisesRegex(ValueError,'vertex reference'):
            check.verify(fixture([0]),fixture([0,1],True))

if __name__=='__main__':
    unittest.main()
