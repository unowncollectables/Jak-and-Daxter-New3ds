# Runs scripts/build.sh in WSL Ubuntu from wherever this repo is cloned (spaces OK).
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$wslRoot = (wsl -e wslpath -a "$root").Trim()
& (Join-Path $PSScriptRoot 'ensure-src-mount.ps1')
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
wsl -e bash -lc "cd '$wslRoot' && ./scripts/build.sh"
exit $LASTEXITCODE
