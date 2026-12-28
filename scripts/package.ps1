param([string] $Destination, [string] $Redist)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$release = Join-Path $root 'build/windows/x64/release'
if (!$Destination) { $Destination = Join-Path $root 'delivery/b1-mini-trainer-x64' }
if (!$Redist) {
    $vs = & "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products '*' -version '[16.0,17.0)' -property installationPath
    $Redist = Get-ChildItem "$vs/VC/Redist/MSVC/14.*/x64/Microsoft.VC142.CRT" -Directory |
        Sort-Object FullName -Descending | Select-Object -First 1 -ExpandProperty FullName
}
if (!$Redist) { throw 'Supply -Redist with the VS 2019 x64 Microsoft.VC142.CRT directory.' }
if ((Test-Path $Destination) -or (Test-Path "$Destination.zip")) { throw 'Choose an unused -Destination. Existing packages are preserved.' }
$files = 'b1-mini-trainer.exe','lark.config','fonts/fonts.conf','assets/lark-logo.png','assets/glyphicons-16.png'
$crt = 'msvcp140.dll','vcruntime140.dll','vcruntime140_1.dll'
foreach ($item in $files) { Get-Item -LiteralPath "$release/$item" | Out-Null }
foreach ($item in $crt) { Get-Item -LiteralPath "$Redist/$item" | Out-Null }
New-Item -ItemType Directory -Path $Destination,"$Destination/fonts","$Destination/assets" | Out-Null
foreach ($item in $files) { Copy-Item -LiteralPath "$release/$item" -Destination "$Destination/$item" }
foreach ($item in $crt) { Copy-Item -LiteralPath "$Redist/$item" -Destination $Destination }
Compress-Archive -Path "$Destination/*" -DestinationPath "$Destination.zip"
Get-ChildItem -LiteralPath $Destination -File -Recurse | Select-Object Name,Length
