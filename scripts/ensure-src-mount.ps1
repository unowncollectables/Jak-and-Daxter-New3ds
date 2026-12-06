# Bind-mount the Windows repo at ~/jak-src inside WSL so make CURDIR has no spaces.
# Idempotent. Called by build.ps1 / hostgate.ps1.
$ErrorActionPreference = 'Stop'
$root = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$wslRoot = (wsl -e wslpath -a "$root").Trim()
$link = (wsl -e bash -lc 'echo $HOME/jak-src').Trim()
$script = (wsl -e wslpath -a (Join-Path $PSScriptRoot 'ensure-src-mount.sh')).Trim()
wsl -e bash -lc "sed -i 's/\r`$//' '$script'"
wsl -u root -e bash "$script" "$wslRoot" "$link"
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
