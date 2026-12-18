param([switch]$run)

$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot

if (-not (Get-Command cl -ErrorAction SilentlyContinue)){
    # Ask Visual Studio's locator for the newest complete install with the C++ tools.
    $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    if (-not (Test-Path $vswhere)) { throw 'vswhere.exe not found. Is Visual Studio installed?' }
    $vsPath = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
    if (-not $vsPath) { throw 'No complete Visual Studio install with the C++ tools was found.' }

    & "$vsPath\Common7\Tools\Launch-VsDevShell.ps1" `
    -Arch amd64 -HostArch amd64 -SkipAutomaticLocation | Out-Null
}

if (-not (Test-Path build\build.ninja)){
    cmake -S . -B build -G Ninja
    if($LASTEXITCODE -ne 0){ exit $LASTEXITCODE}
}

cmake --build build
if($LASTEXITCODE -ne 0) {exit $LASTEXITCODE}
if ($run) {.\build\pirouette.exe}