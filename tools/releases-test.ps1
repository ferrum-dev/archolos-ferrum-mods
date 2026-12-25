# Tests releases.ps1 -CheckBump on a throwaway repository with a fake gh.
$ErrorActionPreference = 'Stop'

# a commit hook exports GIT_DIR and friends: they would point git at the real repository
$saved = @(git rev-parse --local-env-vars | Where-Object { Test-Path "env:$_" } | ForEach-Object { Get-Item "env:$_" })
$saved | ForEach-Object { Remove-Item "env:$($_.Name)" }

$repo = Join-Path ([IO.Path]::GetTempPath()) "releases-test-$([guid]::NewGuid())"
function gh { $global:LASTEXITCODE = 0; 'Demo-v1.0.0' }

function Invoke-Git {
    & git -C $repo -c user.name=test -c user.email=test@localhost -c core.autocrlf=false -c core.hooksPath=none @args
    if ($LASTEXITCODE) { throw "git $args failed" }
}

function Set-File($path, $text) {
    New-Item -ItemType Directory -Force (Split-Path "$repo\$path") | Out-Null
    Set-Content "$repo\$path" $text -Encoding ascii
}

# Commits the files on top of the base and says whether the check asks for a new version.
function Test-Bump([hashtable]$files) {
    Invoke-Git checkout -q -B work base
    foreach ($path in $files.Keys) { Set-File $path $files[$path] }
    Invoke-Git add -A
    Invoke-Git commit -q -m change
    try { & "$repo\tools\releases.ps1" -CheckBump base; return $false }
    catch { if ("$_" -notmatch 'raise MOD_VERSION') { throw }; return $true }
}

try {
    New-Item -ItemType Directory -Force "$repo\tools" | Out-Null
    Copy-Item "$PSScriptRoot\releases.ps1" "$repo\tools"
    Set-File 'Demo\mod\Version.h' '#define MOD_VERSION "1.0.0"'
    Invoke-Git init -q
    Invoke-Git add -A
    Invoke-Git commit -q -m base
    Invoke-Git branch base

    $cases = @(
        @{ path = 'Demo\mod\Demo.cpp'; bump = $true }
        @{ path = 'Demo\CMakeLists.txt'; bump = $true }
        @{ path = 'CMakeLists.txt'; bump = $true }
        @{ path = 'cmake\ModCommon.cmake'; bump = $true }
        @{ path = 'tools\get-sdk.ps1'; bump = $true }
        @{ path = 'tools\check.ps1'; bump = $false }
        @{ path = 'Demo\package\README.md'; bump = $false }
    )
    $fail = 0
    foreach ($case in $cases) {
        if ((Test-Bump @{ $case.path = 'x' }) -ne $case.bump) { "FAIL: $($case.path)"; $fail++ }
    }
    if (Test-Bump @{ 'cmake\ModCommon.cmake' = 'x'; 'Demo\mod\Version.h' = '#define MOD_VERSION "1.0.1"' }) {
        'FAIL: a raised version must pass'; $fail++
    }
    "releases.ps1: $($cases.Count + 1) checks, $fail FAIL"
    if ($fail) { throw 'releases.ps1 tests failed' }
} finally {
    if (Test-Path $repo) { Remove-Item -Recurse -Force $repo }
    $saved | ForEach-Object { Set-Item "env:$($_.Name)" $_.Value }
}
