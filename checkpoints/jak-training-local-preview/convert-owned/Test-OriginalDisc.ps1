<#
.SYNOPSIS
Verify the 71 direct game inputs in your own Jak and Daxter USA Rev 1 disc for the exact Build 64864 checklist.
.DESCRIPTION
Reads an ISO9660 disc image and its English VAG table. Checks exact asset bytes, not only filenames.
This is read-only and does not generate converted models, textures, or animations.
#>
[CmdletBinding(DefaultParameterSetName='Kit')]
param(
  [Parameter(Mandatory=$true)][string]$IsoFile,
  [Parameter(Mandatory=$true,ParameterSetName='Kit')][string]$BuilderKit,
  [Parameter(Mandatory=$true,ParameterSetName='Checklist')][string]$Checklist
)

$ErrorActionPreference='Stop'
Add-Type -AssemblyName System.IO.Compression
Add-Type -AssemblyName System.IO.Compression.FileSystem
if ($PSCmdlet.ParameterSetName -eq 'Kit') {
 $kitPath=(Resolve-Path -LiteralPath $BuilderKit -ErrorAction Stop).ProviderPath
 $kit=[IO.Compression.ZipFile]::OpenRead($kitPath)
 try {
  $src=$kit.GetEntry('game-file-checklist.json').Open()
  try{$mem=[IO.MemoryStream]::new();$src.CopyTo($mem);$buf=$mem.ToArray()}finally{$src.Dispose()}
 }finally{$kit.Dispose()}
} else {
 $checkPath=(Resolve-Path -LiteralPath $Checklist -ErrorAction Stop).ProviderPath
 $buf=[IO.File]::ReadAllBytes($checkPath)
}
$manifestDigest=[BitConverter]::ToString([Security.Cryptography.SHA256]::Create().ComputeHash($buf)).Replace('-','').ToLowerInvariant()
if($manifestDigest -ne '2e97536849eabcc9cebe59ca862e329ffd8fa5cc3b0b0bf1734942113396de62'){throw 'Unexpected Build 64864 pin.'}
$all=([Text.Encoding]::UTF8.GetString($buf)|ConvertFrom-Json).files
$rows=@($all | Where-Object {$_.src -cmatch '^[A-Z0-9_]{1,8}\.(CGO|DGO|VIS|STR|VAG|SBK|MUS)$'})
if($rows.Count -ne 71){throw 'Unexpected direct-input count.'}
$isoItem=Get-Item -LiteralPath $IsoFile -ErrorAction Stop
if($isoItem.PSIsContainer -or $isoItem.Extension -ine '.iso' -or $isoItem.Length -ne 1460305920){
 throw 'Expected the matching USA Rev 1 ISO (1,460,305,920 bytes).'
}
$f=[IO.File]::OpenRead($isoItem.FullName)
try{
 $need=@{'VAGDIR.AYB'=$true;'VAGWAD.ENG'=$true}
 foreach($r in $rows){if($r.src -cnotmatch '\.VAG$'){$need[[string]$r.src]=$true}}
 $hits=@{}
 $reader=[IO.BinaryReader]::new($f)
 function Read-At ([long]$pos,[int]$size) {
  if($pos -lt 0 -or $size -lt 0 -or ($pos + $size) -gt $f.Length){throw 'ISO record outside disc.'}
  [void]$f.Seek($pos,[IO.SeekOrigin]::Begin)
  $b=$reader.ReadBytes($size)
  if($b.Length -ne $size){throw 'Short ISO read.'}
  return ,$b
 }
 $pvd=Read-At 32768 2048
 if($pvd[0] -ne 1 -or [Text.Encoding]::ASCII.GetString($pvd,1,5) -ne 'CD001'){throw 'Missing ISO9660 primary volume.'}
 $queue=[System.Collections.Generic.Queue[object]]::new()
 $queue.Enqueue(@(([long][BitConverter]::ToUInt32($pvd,158)*2048),([int][BitConverter]::ToUInt32($pvd,166))))
 $seen=@{}
 while($queue.Count){
  $next=$queue.Dequeue();$pos=[long]$next[0];$sz=[int]$next[1]
  $key="$pos/$sz";if($seen.ContainsKey($key)){continue};$seen[$key]=$true
  if($sz -lt 1 -or $sz -gt 4194304 -or $seen.Count -gt 2000){throw 'Unexpected ISO directory layout.'}
  $data=Read-At $pos $sz
  $i=0
  while($i -lt $data.Length){
   $length=[int]$data[$i]
   if($length -eq 0){$i=($i -bor 2047)+1;continue}
   if($length -lt 34 -or $i+$length -gt $data.Length){throw 'Invalid ISO record.'}
   $nl=[int]$data[$i+32];if($nl -lt 1 -or 33+$nl -gt $length){throw 'Invalid ISO name.'}
   if(-not ($nl -eq 1 -and $data[$i+33] -in 0,1)){
    $nm=([Text.Encoding]::ASCII.GetString($data,$i+33,$nl)-split ';')[0]
    $p=[long][BitConverter]::ToUInt32($data,$i+2)*2048;$n=[long][BitConverter]::ToUInt32($data,$i+10)
    if(($data[$i+25] -band 2) -ne 0){$queue.Enqueue(@($p,$n))}
    elseif($need.ContainsKey($nm)){
     if($hits.ContainsKey($nm)){throw "Ambiguous ISO extent: $nm"}
     $hits[$nm]=@($p,$n)
    }
   }
   $i+=$length
  }
 }
 if($hits.Count -ne $need.Count){throw "Missing direct extent names: $(@($need.Keys|Where-Object{-not $hits.ContainsKey($_)}) -join ', ')"}
 $index=Read-At $hits['VAGDIR.AYB'][0] $hits['VAGDIR.AYB'][1]
 $vagCount=[BitConverter]::ToUInt32($index,0)
 if($vagCount -le 0 -or $vagCount -gt 868 -or 4+$vagCount*12 -gt $index.Length){throw 'Invalid original English voice table.'}
 $voices=@{};$starts=@()
 for($j=0;$j -lt $vagCount;$j++){
  $i=4+$j*12
  $nm=[Text.Encoding]::ASCII.GetString($index,$i,8).TrimEnd([char[]]@([char]0,[char]32))
  $off=[long][BitConverter]::ToUInt32($index,$i+8)*2048
  $voices[$nm]=@($voices[$nm] | Where-Object {$null -ne $_})+@($off)
  $starts+=@($off)
 }
 $sorted=@($starts|Sort-Object -Unique);$bounds=@{};for($j=0;$j -lt $sorted.Count;$j++){
  $bounds[[long]$sorted[$j]]=if($j+1 -lt $sorted.Count){[long]$sorted[$j+1]}else{[long]$hits['VAGWAD.ENG'][1]}
 }
 $wrong=[System.Collections.Generic.List[string]]::new()
 foreach($row in $rows){
  $name=[string]$row.src;$n=[long]$row.size
  if($name -cmatch '\.VAG$'){
    $key=[IO.Path]::GetFileNameWithoutExtension($name);$a=$voices[$key]
    if($a.Count -ne 1 -or [long]$a[0]+$n -gt $bounds[[long]$a[0]]){throw "Unexpected voice range: $name"}
    $pos=[long]$hits['VAGWAD.ENG'][0]+[long]$a[0]
  }else{
    $pos=[long]$hits[$name][0]
    if([long]$hits[$name][1] -ne $n){$wrong.Add($name);continue}
  }
  if($pos -lt 0 -or $pos+$n -gt $f.Length){throw "Invalid extraction extent: $name"}
  [void]$f.Seek($pos,[IO.SeekOrigin]::Begin)
  $d=[Security.Cryptography.SHA256]::Create();$b=[byte[]]::new(1048576)
  try{
   while($n -gt 0){
    $read=$f.Read($b,0,[int][Math]::Min($b.Length,$n))
    if($read -le 0){throw "Short disc read: $name"}
    [void]$d.TransformBlock($b,0,$read,$null,0);$n-=$read
   }
   [void]$d.TransformFinalBlock([byte[]]::new(0),0,0)
   $got=[BitConverter]::ToString($d.Hash).Replace('-','').ToLowerInvariant()
   if($got -ne $row.sha256){$wrong.Add($name)}
  }finally{$d.Dispose()}
 }
 [pscustomobject]@{ExistingOwnIso=$isoItem.Name;RequiredDirectFiles=$rows.Count;DirectFilesMatched=($rows.Count-$wrong.Count);Wrong=$wrong.ToArray();WroteFiles=$false} | ConvertTo-Json -Depth 3
}finally{$f.Dispose()}
