#!/usr/bin/env python3
"""Validate the staged original Geyser Rock reward media before boot."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
import importlib.util
from struct import unpack_from

# English USA Rev 1; verified against the same stock staging inputs as the STR.
SCOUT_VOICE = (198448, "473a8910fca39e213102400f4797d460c20e9f6e67ec81819f4a40ac77aeaaea")


def load_manifest(file):
    spec = importlib.util.spec_from_file_location("jak_owner_original_reward_manifest", file)
    if spec is None or spec.loader is None:
        raise ValueError("Missing the checkpoint's original reward extractor")
    manifest = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(manifest)
    return manifest


def check_staged(directory, expected_streams, expected_voiced):
    issues = []
    if not directory.is_dir():
        return [f"Missing staged game folder: {directory}"]
    for name, (digest, first, second) in expected_streams.items():
        path = directory / name
        try:
            size = path.stat().st_size
            if not 2048 <= size <= 2 ** 21:
                raise ValueError("invalid file size")
            blob = path.read_bytes()
            if len(blob) != size or sha256(blob).hexdigest() != digest:
                raise ValueError("original disc checksum mismatch")
            a, b = unpack_from("<II", blob)
            if (a != 1 or b <= a or unpack_from("<II", blob, 256) != (first, second)
                    or a * 2048 + first > size or b * 2048 + second > size):
                raise ValueError("invalid original chunk layout")
        except (OSError, ValueError) as error:
            issues.append(f"{name}: {error.strerror if isinstance(error, OSError) else error}")
    for name, (size, digest) in expected_voiced.items():
        path = directory / name
        try:
            if path.stat().st_size != size:
                raise ValueError("invalid original voice file size")
            blob = path.read_bytes()
            if len(blob) != size or sha256(blob).hexdigest() != digest:
                raise ValueError("original English voice checksum mismatch")
            if blob[:4] != b"VAGp" or unpack_from(">II", blob, 12) != (size - 48, 48000):
                raise ValueError("invalid original voice header")
        except (OSError, ValueError) as error:
            issues.append(f"{name}: {error.strerror if isinstance(error, OSError) else error}")
    return issues


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("stage", type=Path)
    parser.add_argument("--extractor", type=Path, default=Path(__file__).resolve().parents[1] /
                        "source-authored-geyser-progression/extract-original-reward-streams.py",
                        help="Path to the authored extractor containing the verified disc metadata")
    parser.add_argument("--include-scout-reward", action="store_true",
                        help="Also require the original seven-Fly reward animation and English voice")
    args = parser.parse_args()
    manifest = load_manifest(args.extractor)
    names = tuple(manifest.FIRST_REWARD)
    english = dict(manifest.ENGLISH)
    if args.include_scout_reward:
        names += ("FUCV2",)
        english["FUCV2"] = SCOUT_VOICE
    errors = check_staged(args.stage, {name + ".STR": manifest.ORIGINAL[name + ".STR"] for name in names},
                          {name + ".VAG": english[name] for name in names})
    if errors:
        parser.exit(2, "Original Geyser Rock reward media did not pass staging:\n" +
                    "\n".join(f"  {message}" for message in errors) + "\n")
    print("Original Geyser Rock reward streams and English voice verified: " + ", ".join(names))


if __name__ == "__main__":
    main()
