#!/usr/bin/env python3
import hashlib
from importlib.util import module_from_spec, spec_from_file_location
import json
from pathlib import Path
from struct import pack
import tempfile
import unittest
s=spec_from_file_location('hero_motion',Path(__file__).with_name('rebuild-jak-hero-motion.py'))
motion=module_from_spec(s)
s.loader.exec_module(motion)

def member(name, code):
    obj=pack('<4I',0xffffffff,12,4,len(code))+code+bytes(12)
    return pack('<I60s',len(obj),name.encode())+obj+bytes((-len(obj))&15)

class OwnerAnimationInputs(unittest.TestCase):
    def test_limit_to_two_original_style_roles(self):
        b=pack('<I60s',3,b'GAME')+member('other',b'ignored')+member('eichar',b'jak')+member('sidekick',b'daxter')
        self.assertEqual(motion.original_art_objects(b),{'eichar':b'jak','sidekick':b'daxter'})
        with self.assertRaisesRegex(ValueError,'truncated'):
            motion.original_art_objects(b[:-2])

    def test_missing_and_duplicate_are_rejected(self):
        with self.assertRaisesRegex(ValueError,'missing'):
            motion.original_art_objects(pack('<I60s',1,b'GAME')+member('sidekick',b'daxter'))
        with self.assertRaisesRegex(ValueError,'mismatched'):
            motion.original_art_objects(pack('<I60s',2,b'GAME')+member('sidekick',b'daxter')+member('sidekick',b'other'))

    def test_pins_must_match_before_release(self):
        specs=[dict(src=motion.file_name(h),size=s,sha256='a'*64) for h,(n,s) in motion.HEROES.items()]
        with tempfile.TemporaryDirectory() as t:
            m=Path(t)/'index.json'
            raw=json.dumps({'files':specs}).encode()
            m.write_bytes(raw)
            self.assertEqual(len(motion.checked_index(m,hashlib.sha256(raw).hexdigest())),2)
            with self.assertRaisesRegex(ValueError,'checksum mismatch'):
                motion.checked_index(m,'a'*64)

if __name__=='__main__':
    unittest.main()
