#!/usr/bin/env bash
set -euo pipefail
# First argument: local host directory with hw_egl.h and its EGL includes.
# Second argument: new or existing output directory outside this source tree.
test "$#" -eq 2
egl=$(realpath "$1")
mkdir -p "$2"
out=$(realpath "$2")
here=$(cd -- "$(dirname -- "$0")" && pwd)
cc=${CC:-cc}
arm=${ARM_PREFIX:-arm-none-eabi-}
"${arm}as" -o "$out/probe.o" "$here/actor_phase_probe.S"
"${arm}ld" -T "$here/actor_phase_probe.ld" -o "$out/probe.elf" "$out/probe.o"
"${arm}objcopy" -O binary "$out/probe.elf" "$out/probe.bin"
gate=$("${arm}nm" "$out/probe.elf" | awk '$3=="assistant_exact_gate"{print $1}')
python3 - "$out" "$gate" <<'PY'
from pathlib import Path
from struct import unpack
import sys
out=Path(sys.argv[1])
gate=int(sys.argv[2],16)
p=(out/'probe.bin').read_bytes()
assert 0<len(p)<=0x400 and len(p)%4==0
target=gate-0x21d234-8
assert target%4==0 and -(1<<25)<=target<(1<<25)
branch=0xea000000|((target//4)&0xffffff)
words=unpack(f'<{len(p)//4}I',p)
(out/'probe_generated.h').write_text('#define QA_ASSISTANT_GATE '+hex(branch)+'u\n'
   +'static const uint32_t qa_ops[]={'+', '.join(hex(x)+'u' for x in words)+'};\n')
PY
"$cc" -O2 -Wall -Wextra -Wno-unused-parameter -I"$egl" -I"$egl/include" -I"$out" \
    "$here/probe_front.c" -ldl -l:libEGL.so.1 -l:libGL.so.1 -o "$out/probe_front"
