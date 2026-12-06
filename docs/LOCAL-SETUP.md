# Local setup: Windows + Cursor, builds in WSL Ubuntu

The source stays on the Windows drive and Cursor runs as a normal
Windows app. All Linux-only work (goalc, the qemu host gate, the
devkitARM build) runs in WSL Ubuntu through wrapper scripts. Heavy
outputs and toolchains go in the WSL home (`~/jak-toolchain`) for
speed.

## 1. Get the repo (Windows)
New clone (PowerShell):
```powershell
cd "E:\cursor things"
git clone https://github.com/unowncollectables/Jak-and-Daxter-New3ds.git
cd Jak-and-Daxter-New3ds
git checkout proper-handover
```
Existing clone at `E:\cursor things\Jak-and-Daxter-New3ds`:
```powershell
cd "E:\cursor things\Jak-and-Daxter-New3ds"
git fetch origin
git checkout proper-handover      # or: git checkout -b proper-handover origin/proper-handover
git pull
```
Keep shell scripts at LF line endings. `.gitattributes` enforces this;
if a script fails with `$'\r'`, run `git config core.autocrlf false`
and check out again.

Open the folder in Cursor (File → Open Folder → `E:\cursor things\Jak-and-Daxter-New3ds`).

## 2. One-time toolchain (about 30–60 min, mostly the goalc build)
From PowerShell in the repo:
```powershell
.\scripts\setup-toolchain.ps1
```
This runs `scripts/setup-toolchain.sh` in WSL, which installs or builds:
- the apt packages: build tools, cmake, ninja, nasm, `gcc-arm-none-eabi`,
  newlib (the host-gate compiler), and `libssl-dev` (OpenGOAL's curl);
- devkitPro pacman + `3ds-dev` (devkitARM) in `/opt/devkitpro`;
- `~/jak-toolchain/ctru-b36-prefix`: libctru `0347d0d` + citro3d
  `9f21cf7` built from source (`tools/ctru/COMMITS.txt`). This is the
  matched pair B36/38.1+ ship with; do not use the stock devkitPro
  libctru;
- `~/jak-toolchain/bin/makerom` (Project_CTR release);
- `~/jak-toolchain/bin/qemu-arm-static-7.2` (Debian bookworm package).
  qemu 8+/10 cannot run the gate;
- `~/jak-toolchain/jak-project`: upstream OpenGOAL at
  `tools/opengoal/UPSTREAM_COMMIT` + `tools/opengoal/armv6-goalc-target.patch`.
  Only `goalc-armv6-slice` is built, with `-j3`, into `~/jak-toolchain/goalc-build`.

If passwordless sudo is not set up (typical WSL), the `.ps1` bootstraps
apt via `wsl -u root` first. The repo path is found from each script's
own location, so spaces in the path are fine: the `.ps1` wrappers
bind-mount the repo at `~/jak-src` (make/devkitARM break on spaces in
`CURDIR`; a symlink is not enough because make uses the physical path).
Override the toolchain location with `JAK_TOOLCHAIN`, or the mount
point with `JAK_SRC_LINK`.

## 3. Everyday commands (PowerShell, repo root)
| What | Command |
|---|---|
| Host gate (regenerates the slice, runs PROPER under qemu) | `.\scripts\hostgate.ps1` — must end `verdict=ALL-PASS` |
| Device build + CIA + TMD parse-back + SHA1 | `.\scripts\build.ps1` |
| nm -S drift check | `wsl -e bash -lc "cd \"$(wsl -e wslpath -a (Get-Location).Path)\" && ./scripts/drift.sh OLD.elf NEW.elf"` |
| BYO-ISO guard before any commit | `wsl -e bash -lc "./scripts/clean-guard.sh"` (run from the repo in WSL) |

Each wrapper is just `wsl -e bash -lc "cd '<repo in /mnt/e/...>' && ./scripts/<name>.sh"`.
You can call the `.sh` files directly from a WSL shell too.

## 4. Version and identity
- The build number lives in three places, which must all be bumped
  together: `BUILD_NUM` in `phase1/spike2-b40/source/main.c`,
  `APP_DESCRIPTION` in its `Makefile`, and `BUILD_NUM` in
  `build-cia.sh`. The CIA gets `-ver (N<<10)`, so Build N is version
  N.0.0. The parse-back must print `tmd_ver N.0.0`.
- The title ID is frozen at `0004000004A4D000`, product code
  `CTR-P-JAK1`, rsf `jak-178.rsf`. Never change these.
- For a new build, copy the tree to `phase1/spike2-bNN` and update
  `TREE` in `scripts/common.sh`. Never edit a shipped tree.

## 5. What can't come from the repo
- Game data. It is BYO-ISO: levels/art on the SD card come from
  Nate's own disc through the extract pipeline and are never
  committed.
- The shipped CIAs and SD zips (build outputs). A rebuild has
  identical `nm -S` sizes but is not byte-identical, because of
  embedded build paths.
