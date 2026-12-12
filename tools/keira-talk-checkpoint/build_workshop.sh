#!/usr/bin/env bash
set -euo pipefail
test "$#" -eq 2
here=$(cd -- "$(dirname -- "$0")" && pwd)
egl=$(realpath "$1")
mkdir -p "$2"
out=$(realpath "$2")
cc=${CC:-cc}
arm=${ARM_PREFIX:-arm-none-eabi-}
for a in native_workshop stream_probe; do
  "${arm}as" -o "$out/$a.o" "$here/$a.S"
  "${arm}ld" -T "$here/$a.ld" -o "$out/$a.elf" "$out/$a.o"
  "${arm}objcopy" -O binary "$out/$a.elf" "$out/$a.bin"
  "${arm}nm" "$out/$a.elf" > "$out/$a.sym"
done
python3 - "$out" <<'PY'
from pathlib import Path
from struct import unpack
import sys
out=Path(sys.argv[1])
symbols={r.split()[2]:int(r.split()[0],16) for r in (out/'stream_probe.sym').read_text().splitlines() if len(r.split())==3}
blob=(out/'stream_probe.bin').read_bytes()
assert 0<len(blob)<=0x400 and len(blob)%4==0
def branch(pc,name,op):
    distance=symbols[name]-pc-8
    assert distance%4==0 and -(1<<25)<=distance<(1<<25)
    return hex(op|((distance//4)&0xffffff))+'u'
words=unpack(f'<{len(blob)//4}I',blob)
(out/'probe_generated.h').write_text(
    '#define QA_ASSISTANT_GATE '+branch(0x21d234,'assistant_exact_gate',0xea000000)+'\n'
    '#define QA_STREAM_GATE '+branch(0x4988a0,'watch_assistant_stream',0xeb000000)+'\n'
    +'static const uint32_t qa_ops[]={'+', '.join(hex(w)+'u' for w in words)+'};\n')
PY
"$cc" -O2 -Wall -Wextra -Wno-unused-parameter -I"$egl" -I"$egl/include" \
  -I"$out" -I"$here/../keira-workshop-checkpoint" "$here/stream_probe_front.c" \
  -ldl -l:libEGL.so.1 -l:libGL.so.1 -o "$out/stream_probe_front"
