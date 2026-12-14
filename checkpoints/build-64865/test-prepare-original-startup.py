import hashlib
import importlib.util
import json
from pathlib import Path
import struct
import tempfile
import unittest
import zipfile

spec = importlib.util.spec_from_file_location("startup", Path(__file__).with_name(
    "prepare-original-startup.py"))
startup = importlib.util.module_from_spec(spec)
spec.loader.exec_module(startup)


def archive():
    r = startup.RECORD
    return r.pack(15, b"TIT.DGO") + b"".join(
        r.pack(16, n.encode("ascii")) + bytes([i]) * 16
        for i, n in enumerate(startup.TITLE_OBJECTS))


def stream(n):
    data = bytearray((n + 1) * startup.SECTOR)
    for i in range(n):
        struct.pack_into("<I", data, i * 4, i + 1)
        struct.pack_into("<I", data, 256 + i * 4, 32)
        struct.pack_into("<4I", data, (i + 1) * startup.SECTOR, 0xffffffff, 16, 2, i)
    return data


class StartupTest(unittest.TestCase):
    def test_preserves_every_stream_part(self):
        original = stream(17)
        out = list(startup.stream_parts(original, "logo-loop", 17))
        self.assertEqual(len(out), 17)
        for i, (name, payload) in enumerate(out):
            self.assertEqual(name, f"logo-loop+{i}")
            at = (i + 1) * startup.SECTOR
            self.assertEqual(payload, original[at:at + 32])

    def test_rejects_truncated_and_overlapping_parts(self):
        original = stream(4)
        for offset, value in ((4, 1), (8, 40), (12, 0), (16, 5), (256, 12)):
            bad = original.copy()
            struct.pack_into("<I", bad, offset, value)
            with self.subTest(offset=offset), self.assertRaises(ValueError):
                list(startup.stream_parts(bad, "ndi-intro", 4))
        with self.assertRaises(ValueError):
            list(startup.stream_parts(original[:-1], "ndi-intro", 4))

    def test_rejects_wrong_logo_archive(self):
        self.assertEqual(startup.title_inventory(archive()), list(startup.TITLE_OBJECTS))
        bad = archive().replace(b"logo-volumes", b"xogo-volumes", 1)
        with self.assertRaises(ValueError):
            startup.title_inventory(bad)

    def test_only_exact_inputs_then_privately_stage(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            files = root / "original"
            files.mkdir()
            expected = {f: b"fixture" for f in (*startup.CORE, *startup.LEVELS)}
            expected["TIT.DGO"] = archive()
            for file, _, parts in startup.STREAMS:
                expected[file] = stream(parts)
            for name, data in expected.items():
                (files / name).write_bytes(data)
            pins = [
                dict(src=n, size=len(b), sha256=hashlib.sha256(b).hexdigest())
                for n, b in expected.items()
            ]
            index = root / "fixture-index.json"
            index.write_text(json.dumps(dict(files=pins)))
            with self.assertRaises(ValueError):
                startup.prepare(files, index, root / "never-created")
            self.assertFalse((root / "never-created").exists())
            # Replace the manifest hash only in this test process.
            original = startup.MANIFEST_SHA256
            startup.MANIFEST_SHA256 = hashlib.sha256(index.read_bytes()).hexdigest()
            try:
                preview = startup.prepare(files, index, None)
                self.assertEqual(len(preview["clips"]), 39)
                self.assertEqual(set(files.iterdir()), {files / n for n in expected})
                with self.assertRaises(ValueError):
                    startup.prepare(files, index, files / "child")
                target = root / "private-output"
                actual = startup.prepare(files, index, target)
                self.assertEqual(actual, preview)
                for name in (*startup.CORE, *startup.LEVELS):
                    self.assertEqual((target / name.split(".")[-1] / name).read_bytes(),
                                     expected[name])
                content = (target / "DGO/BOOTCLIP.DGO").read_bytes()
                count, name = startup.RECORD.unpack_from(content)
                self.assertEqual((count, startup.label(name)), (39, "BOOTCLIP.DGO"))
                offset = startup.RECORD.size
                for file, name, count in startup.STREAMS:
                    for expected_name, payload in startup.stream_parts(expected[file], name, count):
                        size, label = startup.RECORD.unpack_from(content, offset)
                        self.assertEqual((size, startup.label(label)), (len(payload), expected_name))
                        offset += startup.RECORD.size
                        self.assertEqual(content[offset:offset + size], payload)
                        offset += size
                self.assertEqual(offset, len(content))
                (files / "LOI2.STR").write_bytes(b"bad")
                with self.assertRaises(ValueError):
                    startup.prepare(files, index, root / "not-created")
                self.assertFalse((root / "not-created").exists())
            finally:
                startup.MANIFEST_SHA256 = original

    def test_verified_owner_zip_never_extracts_unrelated_members(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            source = root / "test-owner-package.zip"
            with zipfile.ZipFile(source, "x") as bundle:
                for file in (*startup.CORE, *startup.LEVELS):
                    bundle.writestr(f"jak3ds/{file}", archive() if file == "TIT.DGO" else b"fixture")
                for name, _, count in startup.STREAMS:
                    bundle.writestr(f"jak3ds/{name}", stream(count))
                bundle.writestr("../ignore-me", b"do not extract")
            with self.assertRaises(ValueError):
                startup.prepare(source, None, root / "not-created")
            self.assertEqual(list(root.iterdir()), [source])
            old = startup.OWNER_PACKAGE_SHA256
            startup.OWNER_PACKAGE_SHA256 = hashlib.sha256(source.read_bytes()).hexdigest()
            try:
                probe = startup.prepare(source, None, None)
                real = startup.prepare(source, None, root / "new-private-workspace")
                self.assertEqual(real, probe)
                self.assertEqual(len(real["clips"]), 39)
                self.assertFalse((root / "ignore-me").exists())
                self.assertFalse((root / "new-private-workspace/ignore-me").exists())
            finally:
                startup.OWNER_PACKAGE_SHA256 = old


if __name__ == "__main__":
    unittest.main()
