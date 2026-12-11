#!/bin/bash
# BYO-ISO guard: fail if anything disc-derived or built is tracked/staged.
set -uo pipefail
cd "$(dirname "$0")/.."
bad=0
files=$(git ls-files --cached --others --exclude-standard)
echo "$files" | grep -iE '\.(iso|cgo|dgo|str|vag|sbk|j3d[tma]|bin|cia|3dsx|elf|smdh|zip|7z|o)$|(^|/)(iso_data|decompiler_out)/|jakp0-.*log' && { echo "BLOCKED: build output or disc-derived file"; bad=1; }
while IFS= read -r f; do [ -f "$f" ] && [ "$(stat -c %s "$f")" -gt 3000000 ] && { echo "BLOCKED: >3 MB $f"; bad=1; }; done <<< "$files"
[ $bad = 0 ] && echo "clean-guard: OK ($(echo "$files" | wc -l) files)"
exit $bad
