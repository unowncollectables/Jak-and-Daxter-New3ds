#!/bin/bash
# Bind-mount $1 (repo root, may contain spaces) at $2 (space-free path).
# Must run as root. Idempotent — skips if already mounted to the right source.
set -euo pipefail
SRC="${1:?repo root}"
LINK="${2:?mount point}"
SRC_PHYS="$(readlink -f "$SRC")"

if [ -L "$LINK" ]; then rm -f "$LINK"; fi
mkdir -p "$LINK"

already=0
if mountpoint -q "$LINK"; then
  if [ -d "$LINK/phase1/spike2-b40" ] && [ "$(cd "$LINK" && pwd -P)" = "$SRC_PHYS" ]; then
    already=1
  else
    umount "$LINK"
  fi
fi

if [ "$already" -eq 0 ]; then
  mount --bind "$SRC_PHYS" "$LINK"
fi

cd "$LINK/phase1/spike2-b43"
case "$(pwd -P)" in
  *' '*) echo "ERROR: physical path still has spaces: $(pwd -P)" >&2; exit 1 ;;
esac
echo "src-mount ok: $(pwd) -> $(pwd -P)"
