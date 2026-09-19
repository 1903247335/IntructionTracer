$zipUrl = "https://downloads.sourceforge.net/project/x64dbg/snapshots/snapshot_2023-06-10_18-05.zip"
$zipPath = Join-Path $env:TEMP "x64dbg-snapshot.zip"
$extractPath = Join-Path $env:TEMP "x64dbg-snapshot-extract"
$dest = Join-Path (Split-Path $PSScriptRoot -Parent) "InstructionTracer\pluginsdk"

if (-not (Test-Path $dest)) {
    New-Item -ItemType Directory -Path $dest -Force | Out-Null
}

Write-Host "Downloading x64dbg snapshot..."
$curl = Get-Command curl.exe -ErrorAction SilentlyContinue
if ($curl) {
    & curl.exe -L $zipUrl -o $zipPath --silent --show-error
} else {
    Invoke-WebRequest -Uri $zipUrl -OutFile $zipPath -UseBasicParsing
}

if (Test-Path $extractPath) {
    Remove-Item $extractPath -Recurse -Force
}
Expand-Archive -Path $zipPath -DestinationPath $extractPath -Force

$libs = Get-ChildItem -Path $extractPath -Recurse -Include "x64dbg.lib", "x64bridge.lib", "x32dbg.lib", "x32bridge.lib"
foreach ($lib in $libs) {
    Copy-Item $lib.FullName -Destination $dest -Force
    Write-Host "Copied $($lib.Name)"
}

Get-ChildItem $dest -Filter "*.lib" | Select-Object Name
