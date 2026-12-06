# Runs scripts/setup-toolchain.sh in WSL Ubuntu from wherever this repo is cloned (spaces OK).
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$wslRoot = (wsl -e wslpath -a "$root").Trim()
wsl -e bash -lc "cd '$wslRoot' && ./scripts/setup-toolchain.sh"
exit $LASTEXITCODE
