# Runs scripts/setup-toolchain.sh in WSL Ubuntu from wherever this repo is cloned (spaces OK).
# If passwordless sudo is unavailable (common on WSL from Windows), bootstrap apt as root first.
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$wslRoot = (wsl -e wslpath -a "$root").Trim()

$needApt = wsl -e bash -lc "command -v cmake >/dev/null && command -v ninja >/dev/null && command -v nasm >/dev/null && command -v arm-none-eabi-gcc >/dev/null; echo `$?"
if ($needApt.Trim() -ne '0') {
  Write-Host "== bootstrap apt packages as WSL root (no passwordless sudo)"
  wsl -u root -e bash -lc "export DEBIAN_FRONTEND=noninteractive; apt-get update && apt-get install -y build-essential git cmake ninja-build nasm python3 wget curl unzip xz-utils binutils gcc-arm-none-eabi libnewlib-arm-none-eabi libssl-dev"
  if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}

wsl -e bash -lc "cd '$wslRoot' && ./scripts/setup-toolchain.sh"
exit $LASTEXITCODE
