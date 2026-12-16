#!/usr/bin/env python3
"""Stage only the appended native Training water type for a pinned local build."""
import argparse
import gzip
import hashlib
import json
from pathlib import Path
import re
import runpy

BASE = {
    "gkmanifest.h": "d5293a0656ba8b4166092cb4930719a4948ec64c3c37db57539836c8cde760a4",
    "gkslice.s": "da854f3bc53251b62eed78307fd9da4c91b5b34c1d295f1c4e44dac9fc9a74c7",
}
BOUNDARY = "a07c36448f4be2f23b363eea61b460a5234e22d7169a012aa7fa340a93de7128"
OLD_STAGER = "a195a84e8c75ae54ed6f42e40cfff283d0eabbbd96921d02f56532a59a0fd75f"
APPENDIX = {
    "water-appendix.s": "0bee4bb73506ed72a4bc8af897b5e67b83c7eec8540bf514cc97631bb3235182",
    "water-appendix.h": "f0bceceb615e10716893ff1df94b776432317e783b6fa07cbb0a389fb9d98961",
}
NEW_BASE = 0xEC500

def pinned(path, digest):
    b = path.read_bytes()
    if hashlib.sha256(b).hexdigest() != digest:
        raise ValueError(f"Unexpected local {path.name}; use the pinned 64896 input.")
    return b.decode()

def keywords(stager, boundary, h, a, compiler_output):
    pinned(stager, OLD_STAGER)
    pinned(boundary, BOUNDARY)
    # The pinned project's helper isolates the new labels/table entries
    # without modifying old function labels or immutable image words.
    m = runpy.run_path(str(stager))["helper"]
    helper = m(Path(stager).parent.parent/"source-only-stock-iris-admission"/"prepare-appendix-boundary.py")
    block, n = helper.get_here(a)
    if 0xC000+n != NEW_BASE:
        raise ValueError("Static ABI moved: do not reuse this compiled appendix.")
    asm,manifest=(pinned(compiler_output/k,digest) for k,digest in APPENDIX.items())
    hx, merged, isolated, report = helper.prepare(h, a, manifest, asm, NEW_BASE)
    if (report["type_names"], report["new_symbol_count"], report["new_function_count"],
        report["new_fixup_count"], report["appendix_bytes"], report["entry"]) != (
            ["training-water"],2,2,2,132,"training-water::top-level"):
        raise ValueError("Unexpected Training pond output.")
    outwords = helper.get_here(merged)[0][1]
    if not outwords.startswith(block[1]):
        raise ValueError("The original static prefix changed.")
    raw = [int(x, 16) for x in re.findall(r'0x([0-9a-f]+)', outwords[len(block[1]):])]
    if len(raw) != 33 or raw[1:4] != [3,0xFFFFFFFF,0] or [raw[i] for i in (5,12,19)] != [0x42200000,0x42200000,0x41A00000]:
        raise ValueError("Original pond ripple layout is missing or misaligned.")
    return hx, merged, isolated, report | {"current_static_start": hex(NEW_BASE)}

def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("base_source", type=Path)
    cli.add_argument("compiler_output", type=Path)
    cli.add_argument("old_stager", type=Path, help="Pinned project's source-only-original-training-water-admission/stage-authored-training-pond-appendix.py")
    cli.add_argument("scratch_output", type=Path)
    args = cli.parse_args()
    if args.scratch_output.exists():
        raise FileExistsError("Choose a new output folder; leave the prior build intact.")
    h,a = (pinned(args.base_source/k,digest) for k,digest in BASE.items())
    helper = args.old_stager.parent.parent/"source-only-stock-iris-admission"/"prepare-appendix-boundary.py"
    hx,gk,appendix,report = keywords(args.old_stager, helper, h, a, args.compiler_output)
    args.scratch_output.mkdir(parents=True, exist_ok=False)
    (args.scratch_output/"gkmanifest.h").write_text(hx)
    (args.scratch_output/"pond-isolated.raw.s").write_text(appendix)
    with gzip.open(args.scratch_output/"gkslice.s.gz","xb",compresslevel=1) as o:
        o.write(gk.encode())
    (args.scratch_output/"layout.json").write_text(json.dumps(report,indent=2)+"\n")
    print(json.dumps(report,indent=2))

if __name__ == "__main__":
    main()
