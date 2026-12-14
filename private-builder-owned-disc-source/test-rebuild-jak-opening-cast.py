import hashlib
from importlib.util import module_from_spec, spec_from_file_location
from pathlib import Path
import tempfile
import unittest

here = Path(__file__).resolve().parent

def source(name):
    spec = spec_from_file_location('test_' + name, here / (name + '.py'))
    m = module_from_spec(spec)
    spec.loader.exec_module(m)
    return m

cast = source('rebuild-jak-opening-cast')
pins = source('rebuild-jak-opening-eyes')


class OriginalCastStaging(unittest.TestCase):
    def setUp(self):
        staging = tempfile.TemporaryDirectory()
        self.addCleanup(staging.cleanup)
        self.path = Path(staging.name) / 'output'
        self.assets = [('first.j3da', b'first'), ('last.j3da', b'last')]
        self.pins = {name: (len(payload), hashlib.sha256(payload).hexdigest())
                     for name, payload in self.assets}

    def finish(self, assets, dry=False):
        return cast.finish(iter(assets), self.pins, self.path, dry, pins)

    def test_integrated_animation_and_mesh_names(self):
        names, actors = cast.names_for(tuple(cast.SCENES))
        self.assertEqual(len(names), 441)
        self.assertEqual(sum(n.endswith('.j3da') for n in names), 429)
        self.assertIn('fishermans-boat-opening.j3dm', names)
        self.assertIn('sage-live-a-21.j3da', names)
        self.assertIn('sage-intro-a-chunk21.j3da', names)
        self.assertIn('assistant', actors)

    def test_check_only_never_writes(self):
        self.assertEqual(self.finish(self.assets, dry=True), 9)
        self.assertFalse(self.path.exists())

    def test_verified_files_staged(self):
        self.assertEqual(self.finish(self.assets), 9)
        self.assertEqual({f.name: f.read_bytes() for f in self.path.iterdir()}, dict(self.assets))

    def test_partial_generation_rolls_back_own_files(self):
        with self.assertRaisesRegex(ValueError, 'does not match'):
            self.finish([self.assets[0], (self.assets[1][0], b'corrupt')])
        self.assertFalse(self.path.exists())

    def test_damaged_or_incomplete_batches_rejected(self):
        with self.assertRaisesRegex(ValueError, 'duplicate'):
            self.finish([self.assets[0]] * 2)
        with self.assertRaisesRegex(ValueError, 'missing 1'):
            self.finish(self.assets[:1])
        self.assertFalse(self.path.exists())

    def test_never_overwrites_existing_user_file(self):
        self.path.mkdir()
        target = self.path / self.assets[0][0]
        target.write_bytes(b'user fixture')
        with self.assertRaises(FileExistsError):
            self.finish(self.assets)
        self.assertEqual(target.read_bytes(), b'user fixture')


if __name__ == '__main__':
    unittest.main()
