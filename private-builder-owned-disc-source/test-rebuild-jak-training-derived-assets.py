import importlib.util
import json
from pathlib import Path
import tempfile
import unittest

P = Path(__file__).with_name("rebuild-jak-training-derived-assets.py")
SPEC = importlib.util.spec_from_file_location("rebuild", P)
M = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(M)

class Derived(unittest.TestCase):
    def setUp(self):
        d = tempfile.TemporaryDirectory()
        self.addCleanup(d.cleanup)
        self.root = Path(d.name)
        self.generated = self.root / "temp"
        self.generated.mkdir()
        for sub in M.PROPS:
            (self.generated / sub).mkdir()
        self.files = {}
        for name in M.OUTPUTS:
            sub = next((p for p, stem in M.PROPS.items() if name.startswith(stem + ".")), "")
            f = self.generated / sub / name
            f.write_bytes(b"fixture " + name.encode())
            self.files[name] = f
        self.pins = {n: (f.stat().st_size, M.sha256(f)) for n, f in self.files.items()}
        self.rows = [{"src": n, "size": size, "sha256": sha} for n, (size, sha) in self.pins.items()]
        self.index = self.root / "index.json"
        self.index.write_text(json.dumps({"files": self.rows}))
        self.dest = self.root / "fresh"

    def test_all_12_inputs_are_verified_before_staging(self):
        pins = M.load_pins(self.index, M.sha256(self.index))
        M.publish(M.checked_files(self.generated, pins), pins, self.dest)
        self.assertEqual({x.name for x in self.dest.iterdir()}, set(M.OUTPUTS))
        self.assertEqual({p.name: M.sha256(p) for p in self.dest.iterdir()},
                         {name: sha for name, (_, sha) in self.pins.items()})

    def test_rejects_unpinned_index(self):
        with self.assertRaisesRegex(ValueError, "index did not match"):
            M.load_pins(self.index, "0" * 64)

    def test_rejects_duplicate_asset_names_even_in_pinned_index(self):
        self.index.write_text(json.dumps({"files": self.rows + self.rows[-1:]}))
        with self.assertRaisesRegex(ValueError, "duplicate"):
            M.load_pins(self.index, M.sha256(self.index))

    def test_one_byte_change_prevents_staging(self):
        f = self.files[M.OUTPUTS[0]]
        f.write_bytes(b"z" + f.read_bytes()[1:])
        with self.assertRaisesRegex(ValueError, "did not reproduce"):
            M.checked_files(self.generated, self.pins)
        self.assertFalse(self.dest.exists())

    def test_does_not_write_to_existing_folder(self):
        self.dest.mkdir()
        tile = self.dest / "save-fixture"
        tile.write_bytes(b"must survive")
        with self.assertRaises(FileExistsError):
            M.publish(self.files, self.pins, self.dest)
        self.assertEqual(list(self.dest.iterdir()), [tile])
        self.assertEqual(tile.read_bytes(), b"must survive")

    def test_rolls_back_if_generated_input_changes_before_copy(self):
        f = self.files[sorted(self.files)[-1]]
        f.write_bytes(b"x" + f.read_bytes()[1:])
        with self.assertRaisesRegex(ValueError, "after copying failed"):
            M.publish(self.files, self.pins, self.dest)
        self.assertFalse(self.dest.exists())

if __name__ == "__main__":
    unittest.main()
