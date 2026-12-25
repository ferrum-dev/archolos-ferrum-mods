# Builds every mod and runs all tests. -Install also copies the DLLs into the game.
param([switch]$Install)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot

$cmake = (Get-Command cmake -ErrorAction SilentlyContinue).Source
if (-not $cmake) {
    $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    $cmake = & $vswhere -latest -products * -find 'Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe'
}
if (-not $cmake) { throw 'CMake not found' }
$ctest = Join-Path (Split-Path $cmake) 'ctest.exe'

& "$PSScriptRoot\get-sdk.ps1"
& $cmake -S $root -B "$root\build" -G 'Visual Studio 17 2022' -A Win32 -Wno-dev | Out-Null
if ($LASTEXITCODE) { throw 'configure failed' }
& $cmake --build "$root\build" --config Release --parallel 8 -- /v:minimal /nologo
if ($LASTEXITCODE) { throw 'build failed' }
& $ctest --test-dir "$root\build" -C Release --output-on-failure --no-tests=error
if ($LASTEXITCODE) { throw 'tests failed' }
& "$PSScriptRoot\releases-test.ps1"

if (-not $Install) { return }
$game = $env:ARCHOLOS_GAME_DIR
if (-not $game) { $game = "${env:ProgramFiles(x86)}\Steam\steamapps\common\TheChroniclesOfMyrtana" }
if (Get-Process Gothic2 -ErrorAction SilentlyContinue) { throw 'The game is running: close it, then install.' }
foreach ($mod in Get-ChildItem $root -Directory | Where-Object { Test-Path "$($_.FullName)\mod\Version.h" }) {
    $new = "$root\build\$($mod.Name)\Release\$($mod.Name).dll"
    $old = "$game\System\Autorun\$($mod.Name).dll"
    if (Test-Path $old) {
        if ((Get-FileHash $old).Hash -eq (Get-FileHash $new).Hash) { continue }
        New-Item -ItemType Directory -Force "$root\backup" | Out-Null
        Copy-Item $old "$root\backup\$($mod.Name)-$(Get-Date -Format yyyyMMdd-HHmmss).dll"
    }
    Copy-Item $new $old
    "installed $($mod.Name)"
}
