# Makes dist\<Mod>-<version>.zip and dist\<Mod>-<version>-manual.zip (after tools\check.ps1).
param([string[]]$Mod)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
if (-not $Mod) { $Mod = (Get-ChildItem $root -Directory | Where-Object { Test-Path "$($_.FullName)\mod\Version.h" }).Name }

foreach ($name in $Mod) {
    if ((Get-Content "$root\$name\mod\Version.h" -Raw) -notmatch 'MOD_VERSION "([^"]+)"') { throw "$name has no version" }
    $version = $Matches[1]
    $stage = "$root\dist\$name-$version"
    if (Test-Path $stage) { Remove-Item -Recurse -Force $stage }
    $game = "$stage\Manual\System\Autorun"
    New-Item -ItemType Directory -Force $game, "$stage\Source\$name" | Out-Null

    Copy-Item "$root\build\$name\Release\$name.dll" $game
    Copy-Item "$root\$name\package\*.md", "$root\LICENSE", "$root\THIRD-PARTY-NOTICES.txt" $stage
    Copy-Item "$root\$name\CMakeLists.txt" "$stage\Source\$name"
    Copy-Item -Recurse "$root\$name\mod", "$root\$name\tests", "$root\$name\package" "$stage\Source\$name"
    Copy-Item -Recurse "$root\CMakeLists.txt", "$root\cmake", "$root\tools" "$stage\Source"

    $sums = Get-ChildItem $stage -Recurse -File | ForEach-Object {
        '{0}  {1}' -f (Get-FileHash $_.FullName).Hash.ToLower(), $_.FullName.Substring($stage.Length + 1).Replace('\', '/')
    }
    Set-Content "$stage\SHA256SUMS.txt" $sums -Encoding ascii

    Compress-Archive -Path "$stage\*" -DestinationPath "$root\dist\$name-$version.zip" -Force
    Compress-Archive -Path "$stage\Manual\*" -DestinationPath "$root\dist\$name-$version-manual.zip" -Force
    & "$PSScriptRoot\Test-Release.ps1" -Mod $name -Version $version
}
