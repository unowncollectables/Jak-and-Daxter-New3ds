# sourced by the scripts: repo root from this file's location, toolchain in WSL home
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TC="${JAK_TOOLCHAIN:-$HOME/jak-toolchain}"
# Make/devkitARM choke on spaces in CURDIR ("cursor things"). A symlink is not
# enough — make uses the physical path — so the PowerShell wrappers bind-mount
# the repo at $JAK_SRC_LINK (default ~/jak-src) before invoking us. TREE points
# through that mount so CURDIR has no spaces.
JAK_SRC_LINK="${JAK_SRC_LINK:-$HOME/jak-src}"
TREE_NAME="${TREE_NAME:-spike2-b66}"
if [[ "$ROOT" != *" "* ]]; then
  TREE="$ROOT/phase1/$TREE_NAME"   # Build 61: no spaces -> no bind mount needed (Linux box)
elif [ -d "$JAK_SRC_LINK/phase1/$TREE_NAME" ] && [ "$(cd "$JAK_SRC_LINK" && pwd -P)" = "$(readlink -f "$ROOT")" ]; then
  TREE="$JAK_SRC_LINK/phase1/$TREE_NAME"
else
  # Fallback: try to bind ourselves (passwordless sudo / already root / wsl.exe).
  mkdir -p "$JAK_SRC_LINK"
  phys_root="$(readlink -f "$ROOT")"
  if ! findmnt -n "$JAK_SRC_LINK" >/dev/null 2>&1 || [ "$(cd "$JAK_SRC_LINK" && pwd -P)" != "$phys_root" ]; then
    if [ "$(id -u)" -eq 0 ]; then
      mountpoint -q "$JAK_SRC_LINK" 2>/dev/null && umount "$JAK_SRC_LINK" 2>/dev/null || true
      mount --bind "$phys_root" "$JAK_SRC_LINK"
    elif sudo -n true 2>/dev/null; then
      sudo mountpoint -q "$JAK_SRC_LINK" 2>/dev/null && sudo umount "$JAK_SRC_LINK" 2>/dev/null || true
      sudo mount --bind "$phys_root" "$JAK_SRC_LINK"
    elif command -v wsl.exe >/dev/null 2>&1; then
      wsl.exe -u root -e bash -c "mountpoint -q '$JAK_SRC_LINK' 2>/dev/null && umount '$JAK_SRC_LINK' 2>/dev/null; mkdir -p '$JAK_SRC_LINK'; mount --bind '$phys_root' '$JAK_SRC_LINK'"
    else
      echo "ERROR: need space-free bind mount at $JAK_SRC_LINK (path has spaces: $ROOT)" >&2
      echo "From PowerShell: wsl -u root -e mount --bind \"$phys_root\" \"$JAK_SRC_LINK\"" >&2
      return 1 2>/dev/null || exit 1
    fi
  fi
  if [ ! -d "$JAK_SRC_LINK/phase1/$TREE_NAME" ]; then
    echo "ERROR: bind mount at $JAK_SRC_LINK did not expose the repo" >&2
    return 1 2>/dev/null || exit 1
  fi
  TREE="$JAK_SRC_LINK/phase1/$TREE_NAME"
fi
export DEVKITPRO="${DEVKITPRO:-/opt/devkitpro}"
export DEVKITARM="$DEVKITPRO/devkitARM"
export JAK_PROJECT="$TC/jak-project"
export RUNG3_OUT="$TC/out/rung3"
