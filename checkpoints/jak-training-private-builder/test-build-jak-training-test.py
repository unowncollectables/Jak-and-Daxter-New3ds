"""Exercise the actual Ports Builder output with short synthetic asset files."""
import hashlib
import importlib.util
import json
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
from unittest.mock import patch

def sha(p):
    return hashlib.sha256(p.read_bytes()).hexdigest()

here = Path(__file__).resolve().parent
s = importlib.util.spec_from_file_location("build_jak", here / "build-jak-training-test.py")
b = importlib.util.module_from_spec(s)
s.loader.exec_module(b)
pb = b.load_checker(Path(sys.argv[1]))
parts = Path(sys.argv[2])
version = json.loads((parts/"manifest.json").read_text())["title_version_raw"]
cia_sha = hashlib.sha256(pb.cia.assemble_cia(str(parts))).hexdigest()
cases = 0

def rejects(fn, contains):
    global cases
    try:
        fn()
    except (ValueError, OSError, pb.cia.CiaError) as exc:
        assert contains in str(exc), (contains,str(exc))
    else:
        raise AssertionError("Expected rejection: " + contains)
    cases += 1

with TemporaryDirectory(dir=here, prefix=".synthetic-builder-fixture-") as tmp:
    tf = Path(tmp)
    source, output, existing, overlay = [tf / x for x in ("input", "output", "existing", "overlay")]
    for folder in (source, existing, overlay):
        folder.mkdir()
    sentinel = existing/"save-test-placeholder"
    sentinel.write_text("existing data must stay")
    names = sorted(pb.REQUIRED)
    for i,n in enumerate(names):
        (source/n).write_text(f"Synthetic test fixture {i}; not original game data")
    (source/"slot3.a").write_text("ordinary unrelated file must be omitted")
    manifest = tf/"manifest.json"
    manifest.write_text(json.dumps({"game":"jak","dest_root":"jak3ds","files":[
        {"src":n,"size":(source/n).stat().st_size,"sha256":sha(source/n)} for n in names]}))
    args = dict(root=source, manifest=manifest, manifest_sha=sha(manifest),
                parts=parts, cia_sha=cia_sha, version=version)
    def run(**opts):
        return b.build(pb, **(args | opts))
    v = run()
    assert v["owner_files_verified"] == len(names) and not v["wrote_output"] and not output.exists()
    cases += 1
    rejects(lambda: run(version=65504,target=output), "smoke")
    rejects(lambda: run(version=version+1,target=output), "requested")
    rejects(lambda: run(manifest_sha="0"*64,target=output), "checklist")
    rejects(lambda: run(cia_sha="0"*64,target=output), "different code")
    rejects(lambda: run(target=existing), "never overwritten")
    assert sentinel.read_text()=="existing data must stay"
    rejects(lambda: run(target=source/"new"), "Keep the output separate")
    item = source/names[-1]
    raw = item.read_bytes()
    wrong = b"X"+raw[1:]
    item.write_bytes(wrong)
    rejects(lambda: run(target=output), "do not match")
    patched=overlay/item.name
    patched.write_bytes(wrong)
    rejects(lambda: run(target=output,overlays=[overlay]), "do not match")
    item.write_bytes(raw)
    rejects(lambda: run(target=output,overlays=[overlay]), "do not match")
    item.write_bytes(wrong)
    patched.write_bytes(raw)
    with patch.object(pb.output, "verify_tree", return_value=["test copy failed"]):
        rejects(lambda: run(target=output,overlays=[overlay]), "did not match")
        assert not output.exists()
    result = run(target=output,overlays=[overlay])
    assert result["files"]==len(names)+1 and result["wrote_output"]
    assert not (output/"jak3ds"/"slot3.a").exists()
    assert sha(output/b.EXPECTED_INSTALLER)==cia_sha
    assert (output/"jak3ds"/item.name).read_bytes()==raw
    assert item.read_bytes()==wrong
    assert all(sha(output/"jak3ds"/n)==sha(source/n) for n in names[:-1])
    assert all((output/"jak3ds"/n).stat().st_ino!=(source/n).stat().st_ino for n in names)
    cases += 1
print(f"{cases} local Builder checks passed; all outputs were disposable and not installed.")
