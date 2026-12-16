[CmdletBinding()]
param(
  [Parameter(Mandatory)][string]$NewestZip,
  [Parameter(Mandatory)][string]$OrbSourceZip,
  [Parameter(Mandatory)][string]$JournalDirectory,
  [Parameter(Mandatory)][string]$NewProfile
)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.IO.Compression.FileSystem
$known = @{
  'money-lod0.j3dm' = 'dc6b6af7e9cfc99c83d48998805f15cbe0d9b81e5f9df784826b903614f4bfdc'
  'money-lod0.j3da' = '0e0df83042d27e70f05dab7ef20a9edf7442feec775ea84321b9e844f3d662a9'
  'money-lod0.j3dl' = '326b5a062d491a3efa7a0b2622e5b1c4d19d930dad3603845e5f4967805f578c'
  'field-journal.raw' = '2e70c6776ae101f561baedc7056971d4059b985646c11e79b6143824551e97e9'
  'autosave-notice.raw' = '2ec717ca2b721a0c312c0c906db4f40bc96b734fe468a0bf0b473c4301f67a52'
  'autosave-wait.raw' = 'f59ee2f92357299c271084a70345bb363d69e76140b0ab50056604efa9d3830c'
}
$NewProfile = [IO.Path]::GetFullPath($NewProfile)
$tempRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath()).TrimEnd([IO.Path]::DirectorySeparatorChar) + [IO.Path]::DirectorySeparatorChar
# Require a new directory directly under the private temp root.
if (!$NewProfile.StartsWith($tempRoot, [StringComparison]::OrdinalIgnoreCase) -or
    $NewProfile.Substring($tempRoot.Length) -notmatch '^jak-[a-zA-Z0-9-]+$' -or
    (Test-Path -LiteralPath $NewProfile)) { throw 'Expected an unused jak-* folder directly under TEMP.' }
$z1 = $z2 = $null
try {
  $z1 = [IO.Compression.ZipFile]::OpenRead((Resolve-Path -LiteralPath $NewestZip).Path)
  $z2 = [IO.Compression.ZipFile]::OpenRead((Resolve-Path -LiteralPath $OrbSourceZip).Path)
  $paths = [Collections.Generic.Dictionary[string,object]]::new([StringComparer]::OrdinalIgnoreCase)
  $total = [long]0
  foreach ($e in $z1.Entries) {
    $n = $e.FullName
    if (!$n.StartsWith('jak3ds/', [StringComparison]::Ordinal) -or $n.EndsWith('/')) { continue }
    if ($n -notmatch '^jak3ds/(?:[a-zA-Z0-9_-]+/)*[a-zA-Z0-9_][a-zA-Z0-9_.-]*$' -or
        ($n -split '/' | Where-Object { $_ -match '(^\.{1,2}$|[.]$|^(CON|PRN|AUX|NUL|COM[1-9]|LPT[1-9])(?:\.|$))' }) -or
        ($n -match '(?i)(/save(?:s)?/|witness|jakp0-s2-log|\.(sav|bin1|iso|chd|cso)$)') -or
        (($e.ExternalAttributes -shr 16) -band 0xf000) -eq 0xa000 -or $e.Length -le 0) { throw "Unsafe test asset entry: $n" }
    $total += $e.Length
    if ($total -gt 1GB) { throw 'Staging exceeds its input limit.' }
    $paths.Add($n, $e)
  }
  foreach ($base in @('money-lod0.j3dm','money-lod0.j3da','money-lod0.j3dl')) {
    $n = "jak3ds/$base"
    if (!$paths.ContainsKey($n)) {
      $all = @($z2.Entries | Where-Object { $_.FullName -ieq $n })
      if ($all.Count -ne 1 -or $all[0].FullName -cne $n) { throw "Expected exactly one $n" }
      $paths.Add($n,$all[0])
    }
    $s = $paths[$n].Open()
    try { if ((Get-FileHash -InputStream $s).Hash -ine $known[$base]) { throw "Orb hash mismatch: $n" } }
    finally { $s.Dispose() }
  }
  foreach ($base in @('field-journal.raw','autosave-notice.raw','autosave-wait.raw')) {
    $p = Join-Path $JournalDirectory $base
    if ((Get-FileHash -LiteralPath $p).Hash -ine $known[$base]) { throw "Journal hash mismatch: $base" }
    $n = "jak3ds/journal/$base"
    if ($paths.ContainsKey($n)) { throw "Unexpected duplicate Journal input: $n" }
    $paths.Add($n,$p)
  }
  foreach ($n in @('KERNEL.CGO','GAME.CGO','TIT.DGO','NDINTRO.STR','LOINTRO.STR','VAG/NDINTRO.VAG','VAG/LOINTRO.VAG','SBK/COMMON.SBK','SBK/TRAINING.SBK')) {
    if (!$paths.ContainsKey("jak3ds/$n")) { throw "Required asset not staged: $n" }
  }
  # Never reuse a directory, installed title, existing emulator profile or SD.
  New-Item -Type Directory -Path $NewProfile -ErrorAction Stop | Out-Null
  $sdmc = Join-Path $NewProfile 'user/sdmc'
  foreach ($pair in $paths.GetEnumerator()) {
    $destination = Join-Path $sdmc $pair.Key
    [IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($destination)) | Out-Null
    if ($pair.Value -is [string]) { [IO.File]::Copy($pair.Value,$destination,$false) }
    else { [IO.Compression.ZipFileExtensions]::ExtractToFile($pair.Value,$destination,$false) }
  }
  [pscustomobject]@{ AssetCount=$paths.Count; Profile=$NewProfile; RetailTitleArchivePresent=$paths.ContainsKey('jak3ds/TIT.DGO'); Scope='owner-local staging smoke only, not a candidate ZIP' }
} finally {
  if ($null -ne $z2) { $z2.Dispose() }
  if ($null -ne $z1) { $z1.Dispose() }
}
