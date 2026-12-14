from hashlib import sha256
from pathlib import Path
from runpy import run_path
from tempfile import TemporaryDirectory
import unittest

HERE = Path(__file__).resolve().parent
SELECT = run_path(str(HERE / "select-and-check-original-jak-disc-files.py"))
NEW = run_path(str(HERE / "prepare-local-jak-builder-inputs.py"))
STOCK = {"TRA.DGO": b"synthetic training", "VI1.DGO": b"synthetic village"}
DERIVED = {"training-full-tfrag.j3dl": b"synthetic conversion"}
def digest(b):
    return sha256(b).hexdigest()

class Stage(unittest.TestCase):
    def setUp(self):
        self.t = TemporaryDirectory()
        self.addCleanup(self.t.cleanup)
        base = Path(self.t.name).resolve()
        self.inp = base / "converted"
        self.inp.mkdir()
        self.disc = base / "disc.iso"
        self.disc.write_bytes(b"fixture")
        self.dst = base / "staging"
        a = STOCK | DERIVED
        self.manifest = dict(game="jak", dest_root="jak3ds",
                             files=[dict(src=n, size=len(b), sha256=digest(b)) for n,b in a.items()])
        for n, b in DERIVED.items():
            (self.inp / n).write_bytes(b)
        self.called = 0
    def extract(self, disc, stock, helper, dest):
        self.called += 1
        self.assertEqual(disc.read_bytes(), b"fixture")
        self.assertEqual(stock, {n:(len(b), digest(b)) for n,b in STOCK.items()})
        if dest is not None:
            dest.mkdir()
            for n,b in STOCK.items():
                (dest/n).write_bytes(b)
    def check(self, out=None, additional=()):
        return NEW["prepare"](self.manifest, SELECT["stock_selection"], self.extract,
                              None, self.disc, self.inp, out, additional=additional)
    def test_read_only(self):
        result = self.check()
        self.assertEqual(result["direct_files"], 2)
        self.assertEqual(result["converted_files"], 1)
        self.assertFalse(result["wrote_private_staging"])
        self.assertFalse(self.dst.exists())
    def test_new_private_tree(self):
        self.assertTrue(self.check(self.dst)["wrote_private_staging"])
        self.assertEqual({p.name:p.read_bytes() for p in self.dst.iterdir()}, STOCK | DERIVED)
        self.assertEqual({p.name:p.read_bytes() for p in self.inp.iterdir()}, DERIVED)
    def test_merge_multiple_local_outputs(self):
        another = self.inp.with_name("another")
        another.mkdir()
        name = "eye-track.j3ey"
        asset = b"checked fixture"
        (another / name).write_bytes(asset)
        self.manifest["files"].append(dict(src=name, size=len(asset), sha256=digest(asset)))
        self.assertEqual(self.check(self.dst, (another,))["converted_files"], 2)
        self.assertEqual((self.dst / name).read_bytes(), asset)

    def test_stale_duplicate_fails_before_disc_or_stage(self):
        another = self.inp.with_name("another")
        another.mkdir()
        name, asset = next(iter(DERIVED.items()))
        (another / name).write_bytes(b"." * len(asset))
        with self.assertRaisesRegex(ValueError, "does not match"):
            self.check(self.dst, (another,))
        self.assertEqual(self.called, 0)
        self.assertFalse(self.dst.exists())

    def test_identical_duplicate_allowed(self):
        another = self.inp.with_name("another")
        another.mkdir()
        name, asset = next(iter(DERIVED.items()))
        (another / name).write_bytes(asset)
        self.assertEqual(self.check(self.dst, (another,))["converted_files"], 1)
        self.assertEqual((self.dst / name).read_bytes(), asset)

    def test_no_staging_inside_an_additional_source(self):
        another = self.inp.with_name("another")
        another.mkdir()
        with self.assertRaisesRegex(ValueError, "outside the input tree"):
            self.check(another / "nested", (another,))
        self.assertEqual(self.called, 0)
        self.assertFalse((another / "nested").exists())

    def test_wrong_converted_hash_does_not_touch_disc_or_output(self):
        name, content = next(iter(DERIVED.items()))
        (self.inp / name).write_bytes(bytes([content[0]^1])+content[1:])
        with self.assertRaisesRegex(ValueError, "does not match"):
            self.check(self.dst)
        self.assertEqual(self.called, 0)
        self.assertFalse(self.dst.exists())
    def test_changed_converted_file_during_copy_rolls_back(self):
        name = next(iter(DERIVED))
        prior_extract = self.extract
        def changing_input(disc, stock, helper, dest):
            prior_extract(disc, stock, helper, dest)
            (self.inp / name).write_bytes(b"X" * len(DERIVED[name]))
        self.extract = changing_input
        with self.assertRaisesRegex(ValueError, "does not match"):
            self.check(self.dst)
        self.assertFalse(self.dst.exists())
        self.assertEqual(self.disc.read_bytes(), b"fixture")

    def test_direct_file_fails_postcopy_check(self):
        prior_extract = self.extract
        def incorrect_source(disc, stock, helper, dest):
            prior_extract(disc, stock, helper, dest)
            (dest / "TRA.DGO").write_bytes(b"X" * len(STOCK["TRA.DGO"]))
        self.extract = incorrect_source
        with self.assertRaisesRegex(ValueError, "does not match"):
            self.check(self.dst)
        self.assertFalse(self.dst.exists())

    def test_existing_folder_unchanged(self):
        self.dst.mkdir()
        save = self.dst/"unrelated-save"
        save.write_bytes(b"mine")
        with self.assertRaises(FileExistsError):
            self.check(self.dst)
        self.assertEqual(save.read_bytes(), b"mine")
        self.assertEqual(self.called, 0)
    def test_no_write_into_source_tree(self):
        with self.assertRaises(ValueError):
            self.check(self.inp/"nested")
        self.assertFalse((self.inp/"nested").exists())

if __name__ == "__main__":
    unittest.main()
