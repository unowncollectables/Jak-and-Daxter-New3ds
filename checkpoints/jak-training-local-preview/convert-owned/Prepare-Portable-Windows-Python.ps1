param(
    [Parameter(Mandatory=$true)][string]$VerifiedDownloadFolder,
    [Parameter(Mandatory=$true)][string]$NewLocalWorkFolder
)
$ErrorActionPreference = 'Stop'
$zip = 'cpython-3.12.16+20261211-x86_64-pc-windows-msvc-install_only_stripped.tar.gz'
$numpy = 'numpy-2.3.5-cp312-cp312-win_amd64.whl'
$pillow = 'pillow-13.0.0-cp312-cp312-win_amd64.whl'
$pins = @{
    $zip = '7e10570ab4d0c7b21560f86ddf8b2214f4192a9ec4428c57b8250adab68755cd'
    $numpy = '86945f2ee6d10cdfd67bcb4069c1662dd711f7e2a4343db5cecec06b87cf31aa'
    $pillow = 'ff3fe9eb621fbb9db4c4be33ab946f6bac5f98ab50ca8d3260503653656c961b'
}
$source = Get-Item -LiteralPath $VerifiedDownloadFolder
if (!$source.PSIsContainer) { throw 'Choose the local folder of exact tool downloads.' }
$owner = [System.IO.Path]::GetFullPath($NewLocalWorkFolder)
$parent = Get-Item -LiteralPath (Split-Path -Parent $owner)
if (!$parent.PSIsContainer -or (Test-Path -LiteralPath $owner)) { throw 'Choose a new local work folder.' }
if ($parent.Attributes -band [IO.FileAttributes]::ReparsePoint) { throw 'Choose an ordinary local work folder.' }
$paths = @{}
foreach ($name in $pins.Keys) {
    $candidate = Get-Item -LiteralPath (Join-Path $source.FullName $name)
    if ($candidate.PSIsContainer -or ($candidate.Attributes -band [IO.FileAttributes]::ReparsePoint)) {
        throw "Expected a checked regular archive: $name"
    }
    $actual = (Get-FileHash -LiteralPath $candidate.FullName -Algorithm SHA256).Hash
    if ($actual -ne $pins[$name]) { throw "Archive hash does not match: $name" }
    $paths[$name] = $candidate.FullName
}

$tar = Join-Path ([Environment]::SystemDirectory) 'tar.exe'
if (!(Test-Path -LiteralPath $tar -PathType Leaf)) { throw 'Windows built-in tar.exe is not available.' }
$root = New-Item -Path $owner -ItemType Directory
& $tar -xf $paths[$zip] -C $root.FullName
if ($LASTEXITCODE -ne 0) { throw 'The pinned Python archive did not extract.' }
$exe = Join-Path $root.FullName 'python\python.exe'
if (!(Test-Path -LiteralPath $exe -PathType Leaf)) { throw 'Missing portable Python executable.' }

# Dependencies stay within the new work folder; never use or change global site packages.
$vendor = Join-Path $root.FullName 'python\Lib\site-packages'
if (!(Test-Path -LiteralPath $vendor -PathType Container)) {
    $null = New-Item -Path $vendor -ItemType Directory
}
$extractWheel = @'
from pathlib import Path, PurePosixPath
import re, shutil, sys, zipfile
vendor = Path(sys.argv[1]).resolve(strict=True)
for f in sys.argv[2:]:
    with zipfile.ZipFile(f) as z:
        for m in z.infolist():
            p = PurePosixPath(m.filename)
            if p.is_absolute() or '..' in p.parts or not p.parts or any(':' in x or '\\' in x for x in p.parts):
                raise ValueError(f'Invalid archive entry: {m.filename}')
            top = p.parts[0]
            if not re.fullmatch(r'PIL|pillow\.libs|numpy(?:\.libs)?|(?:numpy|pillow)-[0-9.]+\.dist-info', top):
                # Wheels may additionally contain console scripts under .data.
                # The converter imports only the libraries and never installs the scripts.
                if top.endswith('.data'):
                    continue
                raise ValueError(f'Unexpected wheel payload: {top}')
            out = vendor.joinpath(*p.parts)
            if m.is_dir():
                out.mkdir(parents=True, exist_ok=True)
            else:
                out.parent.mkdir(parents=True, exist_ok=True)
                with z.open(m) as src, out.open('xb') as dst:
                    shutil.copyfileobj(src, dst)
sys.path.insert(0, str(vendor))
import numpy, PIL, PIL.Image
assert (numpy.__version__, PIL.__version__) == ('2.3.5', '13.0.0')
print('Portable Python, NumPy, and Pillow verified')
'@
& $exe -I -B -c $extractWheel $vendor $paths[$numpy] $paths[$pillow]
if ($LASTEXITCODE -ne 0) { throw 'The portable conversion dependencies did not start.' }
Write-Output "Use the checked local interpreter and vendor path in this work folder only."
