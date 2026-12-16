param([Parameter(Mandatory)][string]$Archive)
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName System.IO.Compression.FileSystem
$required = @{
    'jak3ds/money-lod0.j3dm' = @(8372, 'dc6b6af7e9cfc99c83d48998805f15cbe0d9b81e5f9df784826b903614f4bfdc')
    'jak3ds/money-lod0.j3da' = @(557, '0e0df83042d27e70f05dab7ef20a9edf7442feec775ea84321b9e844f3d662a9')
    'jak3ds/money-lod0.j3dl' = @(38454, '326b5a062d491a3efa7a0b2622e5b1c4d19d930dad3603845e5f4967805f578c')
}
$z = [IO.Compression.ZipFile]::OpenRead((Resolve-Path -LiteralPath $Archive).Path)
$errors = [Collections.Generic.List[string]]::new()
try {
    $cia = @($z.Entries | Where-Object { $_.FullName -like '*.cia' })
    if ($cia.Count -ne 1 -or $cia[0].FullName -cnotlike 'cias/*' -or $cia[0].Length -eq 0) {
        $errors.Add('Expected exactly one nonempty CIA under cias/.')
    }
    foreach ($name in ($required.Keys | Sort-Object)) {
        $matches = @($z.Entries | Where-Object { ($_.FullName -replace '\\','/') -ieq $name })
        if ($matches.Count -ne 1 -or $matches[0].FullName -cne $name) {
            $errors.Add("Missing, misnamed, or duplicated: $name")
            continue
        }
        $e = $matches[0]
        if ($e.Length -ne $required[$name][0]) {
            $errors.Add("Wrong size: $name")
            continue
        }
        $s = $e.Open()
        try { $digest = (Get-FileHash -InputStream $s -Algorithm SHA256).Hash }
        finally { $s.Dispose() }
        if ($digest -ine $required[$name][1]) { $errors.Add("Wrong original payload: $name") }
    }
} finally { $z.Dispose() }
if ($errors.Count) { throw ($errors -join [Environment]::NewLine) }
'One CIA and three pinned stock Orb files present. Runtime and handheld validation are separate.'
