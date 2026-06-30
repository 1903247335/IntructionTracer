$zipUrl = "https://sourceforge.net/projects/x64dbg/files/snapshots/snapshot_2023-06-10_18-05.zip/download"
$zipPath = Join-Path $env:TEMP "x64dbg-sdk.zip"
$extractPath = Join-Path $env:TEMP "x64dbg-sdk-extract"
$dest = "e:\c++\InstructionTracer\InstructionTracer\pluginsdk"

Write-Host "Downloading x64dbg SDK..."
Invoke-WebRequest -Uri $zipUrl -OutFile $zipPath -UseBasicParsing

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
