"""Test positive, missing, truncated, same-size-corrupt, and header-invalid cases."""
from hashlib import sha256
from pathlib import Path
from runpy import run_path
from struct import pack_into
from tempfile import TemporaryDirectory

check = run_path(str(Path(__file__).with_name("verify-first-reward-staging.py")))["check_staged"]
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
