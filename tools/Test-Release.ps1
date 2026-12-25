# Checks the two archives of a mod release.
param([Parameter(Mandatory)][string]$Mod, [Parameter(Mandatory)][string]$Version)
$ErrorActionPreference = 'Stop'
$dist = Join-Path (Split-Path $PSScriptRoot) 'dist'
Add-Type -AssemblyName System.IO.Compression.FileSystem

function Get-Entries($zip) {
    $archive = [IO.Compression.ZipFile]::OpenRead($zip)
    try { $archive.Entries | ForEach-Object { $_.FullName.Replace('\', '/') } } finally { $archive.Dispose() }
}

$full = @(Get-Entries "$dist\$Mod-$Version.zip")
$manual = @(Get-Entries "$dist\$Mod-$Version-manual.zip")
$required = "Manual/System/Autorun/$Mod.dll", 'README.md', 'README_RU.md', 'CHANGELOG.md', 'LICENSE',
    'THIRD-PARTY-NOTICES.txt', 'SHA256SUMS.txt', "Source/$Mod/mod/Version.h"
$missing = @($required | Where-Object { $full -notcontains $_ })
if ($manual -notcontains "System/Autorun/$Mod.dll") { $missing += "manual: System/Autorun/$Mod.dll" }
if ($missing) { throw "$Mod $Version release lacks: $($missing -join ', ')" }
"$Mod $Version release: ok"
