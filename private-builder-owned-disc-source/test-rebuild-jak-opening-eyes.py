import hashlib
from importlib.util import module_from_spec, spec_from_file_location
import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

path = Path(__file__).resolve().with_name('rebuild-jak-opening-eyes.py')
spec = spec_from_file_location('local_eye_pack', path)
module = module_from_spec(spec)
spec.loader.exec_module(module)


class EyePreparation(unittest.TestCase):
    sample = 'eichar-live-b-0.j3ey'
    payload = b'eye fixture: authored data is not required to test packaging'

    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.base = Path(folder.name)
        self.manifest = self.base / 'index.json'
        self.output = self.base / 'new-output'
        self.row = {'src': self.sample, 'size': len(self.payload),
                    'sha256': hashlib.sha256(self.payload).hexdigest()}
        self.set_index([self.row])

    def set_index(self, rows):
        self.manifest.write_text(json.dumps({'files': rows}))
        self.sha = module.digest(self.manifest)

    def fake_tool(self, argv, **kwargs):
        out = Path(argv[-2])
        out.mkdir()
        (out / self.sample).write_bytes(self.payload)

    def run_fake(self, *, check=False, corrupt=False):
        def bad_tool(argv, **kwargs):
            self.fake_tool(argv, **kwargs)
            (Path(argv[-2]) / self.sample).write_bytes(b'tampered')

        with patch.dict(module.SET_NAMES, {'misty': frozenset({self.sample})}), \
                patch.object(module.subprocess, 'run', side_effect=bad_tool if corrupt else self.fake_tool):
            return module.run(self.base, self.base, self.base, self.manifest, self.sha,
                              self.output, ('misty',), check_only=check)

    def test_exact_group_sizes(self):
        self.assertEqual({group: len(values) for group, values in module.SET_NAMES.items()},
                         {'misty': 110, 'sage': 170})
        self.assertFalse(module.SET_NAMES['misty'] & module.SET_NAMES['sage'])

    def test_preview_no_output(self):
        summary = self.run_fake(check=True)
        self.assertEqual(summary['verified_eye_assets'], 1)
        self.assertFalse(self.output.exists())
        self.assertFalse(list(self.base.glob('.jak-opening-derivation-*')))

    def test_verified_local_output(self):
        summary = self.run_fake()
        self.assertEqual(summary['bytes'], len(self.payload))
        self.assertEqual((self.output / self.sample).read_bytes(), self.payload)

    def test_existing_output_remains_untouched(self):
        self.output.mkdir()
        (self.output / 'keep').write_bytes(b'untouched')
        with self.assertRaises(ValueError):
            self.run_fake()
        self.assertEqual((self.output / 'keep').read_bytes(), b'untouched')

    def test_wrong_output_never_staged(self):
        with self.assertRaisesRegex(ValueError, 'does not match the tested candidate'):
            self.run_fake(corrupt=True)
        self.assertFalse(self.output.exists())
        self.assertFalse(list(self.base.glob('.jak-opening-derivation-*')))

    def test_manifest_pin_checked_first(self):
        with self.assertRaisesRegex(ValueError, 'digest does not match'):
            module.verify_pins(self.manifest, '0' * 64, frozenset({self.sample}))

    def test_duplicate_manifest_pin_rejected(self):
        self.set_index([self.row, self.row])
        with self.assertRaisesRegex(ValueError, 'duplicate'):
            self.run_fake()

    def test_missing_manifest_pin_rejected(self):
        self.set_index([])
        with self.assertRaisesRegex(ValueError, 'missing 1 required file'):
            self.run_fake()


if __name__ == '__main__':
    unittest.main()
