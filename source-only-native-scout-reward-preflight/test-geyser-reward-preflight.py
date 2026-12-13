"""Test positive, missing, truncated, same-size-corrupt, and header-invalid cases."""
from hashlib import sha256
from pathlib import Path
from runpy import run_path
from struct import pack_into
from tempfile import TemporaryDirectory

check = run_path(str(Path(__file__).with_name("verify-geyser-reward-staging.py")))["check_staged"]
stream = bytearray(8192)
pack_into("<II", stream, 0, 1, 2)
pack_into("<II", stream, 256, 2048, 2048)
voice = bytearray(80)
voice[:4] = b"VAGp"
pack_into(">II", voice, 12, len(voice) - 48, 48000)
streams = {"ACTUAL.STR": (sha256(stream).hexdigest(), 2048, 2048)}
voices = {"ACTUAL.VAG": (len(voice), sha256(voice).hexdigest())}
with TemporaryDirectory() as temp:
    p = Path(temp)
    assert len(check(p / "missing", streams, voices)) == 1
    v, s = p / "ACTUAL.VAG", p / "ACTUAL.STR"
    v.write_bytes(voice)
    assert check(p, streams, voices)[0].startswith("ACTUAL.STR:")
    s.write_bytes(stream)
    assert check(p, streams, voices) == []
    s.write_bytes(stream[:-1])
    assert "checksum mismatch" in check(p, streams, voices)[0]
    s.write_bytes(stream)
    altered = bytearray(voice)
    altered[-1] = 3
    v.write_bytes(altered)
    assert "voice checksum mismatch" in check(p, streams, voices)[0]
    altered[:4] = b"xxxx"
    v.write_bytes(altered)
    assert "voice header" in check(p, streams, {v.name: (len(altered), sha256(altered).hexdigest())})[0]
    pack_into("<II", stream, 0, 1, 9)
    s.write_bytes(stream)
    assert "chunk layout" in check(p, {s.name: (sha256(stream).hexdigest(), 2048, 2048)}, {})[0]
print("Reward-stage preflight: all synthetic assertions passed.")

# The two previously required rewards still work without the opt-in. The
# Scout Fly stage cannot be accepted if its same-named animation is missing
# or a different voice file has been placed there.
from subprocess import run
from sys import executable
api = run_path(str(Path(__file__).with_name("verify-geyser-reward-staging.py")))
scout_ok = api["SCOUT_VOICE"]
assert scout_ok[0] == 198448 and len(scout_ok[1]) == 64
with TemporaryDirectory() as temp:
    p = Path(temp)
    first, other, scout = "FUCV7", "FUCV3", "FUCV2"
    meta = p / "test_manifest.py"
    stream_data = bytes(stream)
    raw = bytearray(stream_data)
    pack_into("<II", raw, 0, 1, 2)
    stream_data = bytes(raw)
    vo = bytes(voice)
    expected = {k + ".STR": (sha256(stream_data).hexdigest(), 2048, 2048)
                for k in (first, other, scout)}
    meta.write_text(f"FIRST_REWARD = {(first, other)!r}\n"
                    f"ORIGINAL = {expected!r}\n"
                    f"ENGLISH = {{'FUCV7': {(len(vo), sha256(vo).hexdigest())!r}, "
                    f"'FUCV3': {(len(vo), sha256(vo).hexdigest())!r}}}\n")
    for k in (first, other):
        (p/(k + ".VAG")).write_bytes(vo)
        (p/(k + ".STR")).write_bytes(stream_data)
    (p/(scout + ".VAG")).write_bytes(vo)
    cli = [executable, str(Path(__file__).with_name("verify-geyser-reward-staging.py")),
           str(p), "--extractor", str(meta)]
    assert run(cli, capture_output=True).returncode == 0
    staged = run(cli + ["--include-scout-reward"], capture_output=True, text=True)
    assert staged.returncode == 2 and "FUCV2.STR:" in staged.stderr and "FUCV2.VAG:" in staged.stderr
    (p/(scout + ".STR")).write_bytes(stream_data)
    staged = run(cli + ["--include-scout-reward"], capture_output=True, text=True)
    assert staged.returncode == 2 and "FUCV2.STR:" not in staged.stderr and "FUCV2.VAG:" in staged.stderr
print("Scout reward opt-in tests: default, missing stream, and wrong voice passed.")
