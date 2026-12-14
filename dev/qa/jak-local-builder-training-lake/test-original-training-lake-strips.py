#!/usr/bin/env python3
from importlib.util import module_from_spec, spec_from_file_location
from pathlib import Path
import unittest

spec=spec_from_file_location('lake',Path(__file__).with_name('rebuild-jak-original-training-lake.py'))
lake=module_from_spec(spec)
spec.loader.exec_module(lake)

class NativeStripTests(unittest.TestCase):
    def test_forward_winding_and_native_restart(self):
        self.assertEqual(lake.expand_strip([10,11,12,13,-1,20,21,22,23]),
                         [10,11,12, 11,13,12, 20,21,22, 21,23,22])
    def test_short_pieces_do_not_generate_geometry(self):
        self.assertEqual(lake.expand_strip([-1,1,-1,2,3,-1]), [])
        with self.assertRaises(ValueError):
            lake.expand_strip([1,-2,3])

if __name__=='__main__':
    unittest.main()
