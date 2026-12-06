#!/bin/bash
# Clone upstream jak-project at the pinned commit, apply the ARMv6 target patch,
# build only goalc-armv6-slice at -j3 (-j7 OOM-kills cc1plus).
set -euo pipefail
source "$(dirname "$0")/common.sh"
COMMIT=$(cat "$ROOT/tools/opengoal/UPSTREAM_COMMIT")
if [ ! -d "$JAK_PROJECT/.git" ]; then
  git clone -q https://github.com/open-goal/jak-project.git "$JAK_PROJECT"
fi
cd "$JAK_PROJECT"
if ! git diff --quiet HEAD -- || [ -n "$(git status --porcelain --untracked-files=no)" ]; then
  echo "jak-project has local changes; resetting to $COMMIT + patch"; git reset -q --hard; git clean -qfd goalc common
fi
git fetch -q origin "$COMMIT" 2>/dev/null || true
git checkout -q "$COMMIT"
git apply --index "$ROOT/tools/opengoal/armv6-goalc-target.patch"
cmake -S "$JAK_PROJECT" -B "$TC/goalc-build" -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ -DSDL_UNIX_CONSOLE_BUILD=ON
ninja -C "$TC/goalc-build" -j3 goalc-armv6-slice
mkdir -p "$JAK_PROJECT/armv6-bin"
cp "$TC/goalc-build/goalc/goalc-armv6-slice" "$JAK_PROJECT/armv6-bin/"
echo "goalc: $JAK_PROJECT/armv6-bin/goalc-armv6-slice (must run from inside jak-project)"
