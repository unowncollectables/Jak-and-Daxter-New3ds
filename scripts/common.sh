# sourced by the scripts: repo root from this file's location, toolchain in WSL home
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TC="${JAK_TOOLCHAIN:-$HOME/jak-toolchain}"
TREE="$ROOT/phase1/spike2-b40"
export DEVKITPRO="${DEVKITPRO:-/opt/devkitpro}"
export DEVKITARM="$DEVKITPRO/devkitARM"
export JAK_PROJECT="$TC/jak-project"
export RUNG3_OUT="$TC/out/rung3"
