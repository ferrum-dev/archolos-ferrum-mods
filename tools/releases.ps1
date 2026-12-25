# For CI. -CheckBump <base>: fail if a released mod's code changed without a new version.
# Without it: publish a GitHub release for every mod version that has none yet.
param([string]$CheckBump)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$released = @(gh release list --limit 500 --json tagName --jq '.[].tagName')
if ($LASTEXITCODE) { throw 'gh release list failed' }

foreach ($mod in Get-ChildItem $root -Directory | Where-Object { Test-Path "$($_.FullName)/mod/Version.h" }) {
    $name = $mod.Name
    if ((Get-Content "$($mod.FullName)/mod/Version.h" -Raw) -notmatch 'MOD_VERSION "([^"]+)"') { throw "$name has no version" }
    $version = $Matches[1]
    $tag = "$name-v$version"
    if ($CheckBump) {
        # the mod's own sources and everything shared that goes into its DLL
        $changed = @(git -C $root diff --name-only "$CheckBump...HEAD" -- "$name/mod" "$name/CMakeLists.txt" `
            CMakeLists.txt cmake tools/get-sdk.ps1)
        if ($changed -and $released -contains $tag) { throw "$name changed but $tag is already released: raise MOD_VERSION" }
    } elseif ($released -notcontains $tag) {
        # release notes: the section of this version in the changelog
        $text = Get-Content "$($mod.FullName)/package/CHANGELOG.md" -Raw
        if ($text -notmatch "(?ms)^## $([regex]::Escape($version))\b[^\n]*\n(.*?)(?=^## |\z)") { throw "$name has no changelog entry for $version" }
        $notes = Join-Path $root "dist/$tag.md"
        Set-Content $notes ($Matches[1].Trim()) -Encoding utf8
        gh release create $tag "$root/dist/$name-$version.zip" "$root/dist/$name-$version-manual.zip" `
            --title "$name $version" --notes-file $notes --target (git -C $root rev-parse HEAD)
        if ($LASTEXITCODE) { throw "release $tag failed" }
    }
}
