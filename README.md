# Mods for The Chronicles of Myrtana: Archolos

*Русская версия: [README_RU.md](README_RU.md).*

Union plugins for The Chronicles of Myrtana: Archolos (Gothic II NotR 2.6 fix).

| Mod | What it does |
|---|---|
| [EscEndDialog](EscEndDialog/README.md) | ESC leaves a dialogue |

## Permissions

You may use these mods freely for any purpose, no need to ask: play, put them in mod packs, re-upload, translate, change them, take code into your own mods. One condition comes from the [GPL-3.0-or-later](LICENSE) licence: whoever distributes a changed DLL must provide its source code under the same licence.

The mods are unofficial and come with no warranty. This permission does not cover the game itself or third-party libraries.

## Install

Download a mod's archive from Releases and put the `.dll` into the game's `System\Autorun\` folder while the game is closed. To uninstall, delete that file.

## Build and test

Requires Visual Studio 2022 (C++, CMake) and git.

```powershell
git config core.hooksPath .githooks
tools\check.ps1
```

`check.ps1` downloads the libraries into `deps\`, builds every mod and runs the tests: each mod's logic and loading of each DLL. It also runs before every commit.

## How changes are released

1. A pull request to `main` is built and tested by GitHub Actions. It fails if code of an already released version changed without a new `VERSION`.
2. When the checks pass, a pull request by the repository owner is merged automatically.
3. Every new version gets a release `<Mod>-v<version>` with an archive.

New mod: `tools\new-mod.ps1 -Name Name`.
