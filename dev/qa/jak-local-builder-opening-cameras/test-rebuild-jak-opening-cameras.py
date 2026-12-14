#!/usr/bin/env python3
"""Host checks for local camera command parsing, provenance and atomic output."""
import hashlib
from importlib.util import module_from_spec, spec_from_file_location
import json
from pathlib import Path
import tempfile
import unittest

spec = spec_from_file_location('rebuild_cameras', Path(__file__).with_name('rebuild-jak-opening-cameras.py'))
cam = module_from_spec(spec)
spec.loader.exec_module(cam)

EXAMPLE = """(new 'static 'spool-anim :name "sample" :index 6 :parts 2
:command-list '((0 blackout 0) ; (4 joint "cameraB")
  (5 joint "cameraB") (7 nested ("parentheses ) in strings")) (11 joint "camera")
  (16 joint "cameraB") ) ) (42 joint "camera")"""

class OriginalCameraPacking(unittest.TestCase):
    def test_only_authored_cut_list(self):
        self.assertEqual(cam.cuts_from_goal(EXAMPLE, 'sample', 2, 20),
                         [(0,0),(5,1),(11,0),(16,1)])
        with self.assertRaisesRegex(ValueError, 'invalid camera edits'):
            cam.cuts_from_goal(EXAMPLE, 'sample', 2, 15)
        with self.assertRaisesRegex(ValueError, 'sequence definition'):
            cam.cuts_from_goal(EXAMPLE, 'sample', 3, 20)
        with self.assertRaisesRegex(ValueError, 'unique'):
            cam.cuts_from_goal(EXAMPLE+EXAMPLE, 'sample', 2, 20)

    def test_only_matching_asset_index(self):
        with tempfile.TemporaryDirectory() as t:
            p=Path(t)/'manifest.json'
            def load(rows):
                p.write_text(json.dumps({'files':rows}))
                return hashlib.sha256(p.read_bytes()).hexdigest()
            req={'scene-camera.j3ca'}
            row={'src':'scene-camera.j3ca','size':64,'sha256':'a'*64}
            pin=load([row,{'src':'not-a-camera','size':128,'sha256':'b'*64}])
            self.assertEqual(cam.pinned_cameras(p,pin,req), {row['src']:(64,'a'*64)})
            with self.assertRaisesRegex(ValueError,'digest'):
                cam.pinned_cameras(p,'b'*64,req)
            with self.assertRaisesRegex(ValueError,'invalid pin'):
                cam.pinned_cameras(p,load([row,row]),req)
            with self.assertRaisesRegex(ValueError,'every requested camera'):
                cam.pinned_cameras(p,load([]),req)

    def test_no_overwrite(self):
        with tempfile.TemporaryDirectory() as t:
            out=Path(t)/'new'
            cam.emit(out,[('test.j3ca',b'synthetic')])
            with self.assertRaises(FileExistsError):
                cam.emit(out,[('test.j3ca',b'altered')])
            self.assertEqual((out/'test.j3ca').read_bytes(),b'synthetic')
            symlink=Path(t)/'dangling'
            symlink.symlink_to(out/'does-not-exist')
            with self.assertRaises(FileExistsError):
                cam.emit(symlink,[('test.j3ca',b'altered')])

if __name__=='__main__':
    unittest.main()
