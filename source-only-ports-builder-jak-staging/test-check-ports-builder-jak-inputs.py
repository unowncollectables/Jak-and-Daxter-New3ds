"""Asset-free checks for the private Ports Builder preflight."""
import hashlib
import json
from pathlib import Path
import runpy
from tempfile import TemporaryDirectory
import unittest

CHECK = runpy.run_path(str(Path(__file__).with_name("check-ports-builder-jak-inputs.py")))

class Preflight(unittest.TestCase):
    def setUp(self):
        tmp = TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)
        self.assets = self.root / "game"
        self.assets.mkdir()
        self.manifest = self.root / "manifest.json"
        self.payload = b"synthetic"
        self.rows = [{"src": name, "size": len(self.payload),
                      "sha256": hashlib.sha256(self.payload).hexdigest()}
                     for name in sorted(CHECK["REQUIRED"])]
        for row in self.rows:
            (self.assets / row["src"]).write_bytes(self.payload)

    def make_spec(self):
        self.manifest.write_text(json.dumps(
            {"game": "jak", "dest_root": "jak3ds", "files": self.rows}))
        pin = hashlib.sha256(self.manifest.read_bytes()).hexdigest()
        return CHECK["exact_manifest"](self.manifest, pin)

    def test_valid_owned_folder(self):
        spec = self.make_spec()
        self.assertEqual(CHECK["local_tree"](spec, self.assets), self.assets)
        extra = self.assets / "saves3ds"
        extra.mkdir()
        (extra / "slot3.b").write_text("do not copy or touch me")
        self.assertEqual(CHECK["local_tree"](spec, self.assets), self.assets)
        self.assertEqual((extra / "slot3.b").read_text(), "do not copy or touch me")

    def test_mixed_asset_revision_rejected(self):
        spec = self.make_spec()
        (self.assets / "TRA.DGO").write_bytes(b"different"[:len(self.payload)])
        with self.assertRaisesRegex(ValueError, "TRA.DGO"):
            CHECK["local_tree"](spec, self.assets)

    def test_wrong_checklist_pin_rejected(self):
        self.make_spec()
        with self.assertRaisesRegex(ValueError, "does not match"):
            CHECK["exact_manifest"](self.manifest, "0"*64)

    def test_casefold_duplicate_rejected(self):
        first = self.rows[0]
        self.rows.append({**first, "src": first["src"].swapcase()})
        with self.assertRaisesRegex(ValueError, "duplicate"):
            self.make_spec()

    def test_path_escape_rejected(self):
        self.rows.append({**self.rows[0], "src": "../TRA.DGO"})
        with self.assertRaisesRegex(ValueError, "Invalid"):
            self.make_spec()

    def test_outside_link_rejected(self):
        spec = self.make_spec()
        path = self.assets / "TRA.DGO"
        path.rename(self.root / "source")
        try:
            path.symlink_to(self.root / "source")
        except OSError:
            self.skipTest("OS requires administrative permission for symlinks.")
        with self.assertRaisesRegex(ValueError, "outside"):
            CHECK["local_tree"](spec, self.assets)

if __name__ == "__main__":
    unittest.main()
