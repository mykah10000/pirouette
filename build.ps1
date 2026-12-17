param([switch]$run)

$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot

if (-not (Get-Command cl -ErrorAction SilentlyContinue)){
    & 'C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\Launch-VsDevShell.ps1' `
    -Arch amd64 -HostArch amd64 -SkipAutomaticLocation | Out-Null
}

if (-not (Test-Path build\build.ninja)){
    cmake -S . -B build -G Ninja
    if($LASTEXITCODE -ne 0){ exit $LASTEXITCODE}
}

cmake --build build
if($LASTEXITCODE -ne 0) {exit $LASTEXITCODE}
if ($run) {.\build\pirouette.exe}