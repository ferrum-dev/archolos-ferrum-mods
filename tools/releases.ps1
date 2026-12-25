# For CI. -CheckBump <base>: fail if a released mod's code changed without a new VERSION.
# Without it: publish a GitHub release for every mod version that has none yet.
param([string]$CheckBump)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot
$released = @(gh release list --limit 500 --json tagName --jq '.[].tagName')
if ($LASTEXITCODE) { throw 'gh release list failed' }

foreach ($mod in Get-ChildItem $root -Directory | Where-Object { Test-Path "$($_.FullName)\VERSION" }) {
    $name = $mod.Name
    $version = (Get-Content "$($mod.FullName)\VERSION" -TotalCount 1).Trim()
    $tag = "$name-v$version"
    if ($CheckBump) {
        $changed = @(git -C $root diff --name-only "$CheckBump...HEAD" -- "$name/src" "$name/CMakeLists.txt")
        if ($changed -and $released -contains $tag) { throw "$name changed but $tag is already released: raise $name/VERSION" }
    } elseif ($released -notcontains $tag) {
        gh release create $tag "$root/dist/$name-$version.zip" --title "$name $version" --generate-notes --target (git -C $root rev-parse HEAD)
        if ($LASTEXITCODE) { throw "release $tag failed" }
    }
}
