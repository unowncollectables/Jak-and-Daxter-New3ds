#!/usr/bin/env bash
# Restore into a new work directory from an existing, authorized Build 250 ZIP.
# No save/data writes. The output is for an emulator, not a console installer.
set -euo pipefail
if [[ $# != 2 ]]; then
  printf 'Usage: %s BUILD250_PREVIEW.zip NEW_WORK_DIR\n' "$0" >&2; exit 2
fi
sources="$(cd -- "$(dirname -- "$0")" && pwd)"
archive="$(realpath -- "$1")"
mkdir -m 700 -- "$2"
out="$(cd -- "$2" && pwd)"
arm="${ARM_PREFIX:-arm-none-eabi-}"
mkdir -m 700 "$out/b250" "$out/portal-clock"
cp -- "$sources/read_program.py" "$out/read_program.py"
for n in make_private_cxi.py b250_private_post.S test_private_arm_adapter.py; do
  cp -- "$sources/$n" "$out/portal-clock/$n"
done
python3 - "$archive" "$out/b250" <<'PY'
from hashlib import sha256
from pathlib import Path
import struct,sys,zipfile
z,p=map(Path,sys.argv[1:])
assert sha256(z.read_bytes()).hexdigest()=="d141aed1a7f564e079c9dfe27b1f39e43ebcbf001dd267a19fdf7dcb1451e80e", "wrong B250 ZIP"
with zipfile.ZipFile(z) as a:
    candidates=[n for n in a.namelist() if n.split('/')[-1]=='JakP0-Build250.cia']
    assert len(candidates)==1
    cia=a.read(candidates[0])
assert sha256(cia).hexdigest()=="37f8245ddb63b8533656fca6e64bcecb9ad6f4b60a4b10477b378a981a974b14", "wrong B250 CIA"
hs, cert, ticket, tmd, size = [struct.unpack_from('<I',cia,i)[0] for i in (0,8,12,16,24)]
offset=sum((s+63)&~63 for s in (hs,cert,ticket,tmd))
content=cia[offset:offset+size]
assert sha256(content).hexdigest()=="0d4365666220efb2cb8d5c1e95f9a0b3fa959070080f03450b481ea114c7bbab", "wrong original B250 CXI"
(p/'JakP0-Build250.cia').write_bytes(cia)
(p/'build250-exact-content.cxi').write_bytes(content)
PY
python3 "$out/read_program.py" "$out/b250/JakP0-Build250.cia" "$out/b250/build250-program.bin"
"${arm}as" -mcpu=mpcore -o "$out/portal-clock/adapter.o" "$out/portal-clock/b250_private_post.S"
"${arm}objcopy" -O binary -j .text "$out/portal-clock/adapter.o" "$out/portal-clock/b250_private_post.bin"
(
  cd "$out/portal-clock"
  printf '%s  %s\n' '00608f694813cc2f4e94ae2afe3afae67cdceda0b8ffdf2bd7a3b33e2b791702' 'b250_private_post.bin' | sha256sum -c
  python3 make_private_cxi.py ../b250/JakP0-Build250.cia ../b250/build250-exact-content.cxi b250_private_post.bin b250-portal-private-emulator.cxi
  printf '%s  %s\n' 'b88ee3d55916e985974ff62d744330bd8e1f17b20eeb5b4a4ead82ad791663ef' 'b250-portal-private-emulator.cxi' | sha256sum -c
)
