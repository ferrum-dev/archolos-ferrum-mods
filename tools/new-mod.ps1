# Creates the skeleton of a new mod: tools\new-mod.ps1 -Name MyMod
param([Parameter(Mandatory)][ValidatePattern('^[A-Za-z][A-Za-z0-9]+$')][string]$Name)
$ErrorActionPreference = 'Stop'
$mod = Join-Path (Split-Path $PSScriptRoot) $Name
if (Test-Path $mod) { throw "$mod already exists" }
New-Item -ItemType Directory "$mod\mod", "$mod\tests", "$mod\package" | Out-Null
$ns = $Name.ToLower()

function Write-Text($path, $text) { Set-Content "$mod\$path" $text -Encoding ascii }

Write-Text 'mod\Version.h' "#pragma once`r`n`r`n#define MOD_VERSION `"0.1.0`""
Write-Text 'CMakeLists.txt' 'add_mod()'
Write-Text 'package\README.md' "# $Name"
Write-Text 'package\README_RU.md' "# $Name"
Write-Text 'package\CHANGELOG.md' "# Changelog`r`n`r`n## 0.1.0`r`n- First version."
Write-Text 'package\build-release.ps1' ('& "$PSScriptRoot\..\..\tools\Build-ModRelease.ps1" -Mod ' + $Name)
Write-Text "mod\${Name}Logic.h" @"
// SPDX-License-Identifier: GPL-3.0-or-later
// Decisions of the mod, without the engine, so tests can cover them.
#pragma once

namespace $ns {

inline bool Enabled(int setting) { return setting != 0; }

}
"@
Write-Text "mod\$Name.cpp" @"
// SPDX-License-Identifier: GPL-3.0-or-later
#include <Union/Hook.h>
#include <ZenGin/zGothicAPI.h>

#include "${Name}Logic.h"

namespace {
using namespace Gothic_II_Addon;

// hooks go here
}
"@
Write-Text "tests\${Name}LogicTest.cpp" @"
// SPDX-License-Identifier: GPL-3.0-or-later
#include <cstdio>

#include "../mod/${Name}Logic.h"

int main() {
    const bool ok = ${ns}::Enabled(1) && !${ns}::Enabled(0);
    std::printf("2 checks, %d FAIL\n", ok ? 0 : 1);
    return ok ? 0 : 1;
}
"@
