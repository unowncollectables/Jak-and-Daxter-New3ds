#!/bin/bash
# nm -S drift check: scripts/drift.sh OLD.elf NEW.elf -> symbols whose size changed
# (harness/kernel symbols are expected; library symbols must not move)
set -euo pipefail
source "$(dirname "$0")/common.sh"
NM="$DEVKITARM/bin/arm-none-eabi-nm"
f() { "$NM" -S --defined-only "$1" | awk 'NF==4{print $4, $2}' | grep -v '^gkfn_\|^__gk\|^gk_static\|^\.L' | sort; }
join -a1 -a2 -e MISSING -o 0,1.2,2.2 <(f "$1") <(f "$2") | awk '$2!=$3'
