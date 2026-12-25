# Builds the release archives of this mod: see tools\Build-ModRelease.ps1.
& "$PSScriptRoot\..\..\tools\Build-ModRelease.ps1" -Mod (Split-Path (Split-Path $PSScriptRoot) -Leaf)
