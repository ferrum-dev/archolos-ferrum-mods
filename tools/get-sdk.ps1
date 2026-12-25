# Downloads the libraries all mods build with, at pinned commits, into deps\.
$ErrorActionPreference = 'Stop'
$deps = Join-Path (Split-Path $PSScriptRoot) 'deps'

function Invoke-Git { & git @args; if ($LASTEXITCODE) { throw "git $args failed" } }

$union = Join-Path $deps 'union-api'
if (-not (Test-Path "$union\dependencies\vorbis\CMakeLists.txt")) {
    if (-not (Test-Path "$union\.git")) { Invoke-Git clone -q https://github.com/gothicuef/union-api $union }
    Invoke-Git -C $union checkout -q ed2b9dc8ce33f77826aea3f432745ba51833b55e
    Invoke-Git -C $union submodule init
    # gitlab.xiph.org is often down; GitHub mirrors hold the same commits
    Invoke-Git -C $union config submodule.dependencies/ogg.url https://github.com/xiph/ogg.git
    Invoke-Git -C $union config submodule.dependencies/vorbis.url https://github.com/xiph/vorbis.git
    Invoke-Git -C $union submodule update
}

$gothic = Join-Path $deps 'gothic-api'
if (-not (Test-Path "$gothic\CMakeLists.txt")) {
    Invoke-Git clone -q https://github.com/gothicuef/gothic-api $gothic
    Invoke-Git -C $gothic checkout -q 65fb327c76f58c751468c8e7df917a86a89b9ed1
}
