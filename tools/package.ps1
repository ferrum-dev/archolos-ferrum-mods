# Makes dist\<Mod>-<version>.zip for every mod (after check.ps1).
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
New-Item -ItemType Directory -Force "$root\dist" | Out-Null

$notices = "$root\dist\THIRD-PARTY-NOTICES.txt"
'Libraries linked into the DLLs of these mods.' | Set-Content $notices -Encoding utf8
$licenses = 'union-api\LICENSE', 'gothic-api\LICENSE', 'union-api\dependencies\detours\LICENSE*',
    'union-api\dependencies\zlib\LICENSE', 'union-api\dependencies\ogg\COPYING', 'union-api\dependencies\vorbis\COPYING'
foreach ($license in $licenses) {
    $file = Get-Item "$root\deps\$license" | Select-Object -First 1
    "`r`n===== $license =====`r`n" | Add-Content $notices -Encoding utf8
    Get-Content $file.FullName | Add-Content $notices -Encoding utf8
}

foreach ($mod in Get-ChildItem $root -Directory | Where-Object { Test-Path "$($_.FullName)\VERSION" }) {
    $version = (Get-Content "$($mod.FullName)\VERSION" -TotalCount 1).Trim()
    $files = "$root\build\$($mod.Name)\Release\$($mod.Name).dll", "$($mod.FullName)\README*.md", "$root\LICENSE", $notices
    Compress-Archive -Path $files -DestinationPath "$root\dist\$($mod.Name)-$version.zip" -Force
}
