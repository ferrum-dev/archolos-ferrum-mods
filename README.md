# Archolos mods by ferrum.dev

*Русская версия: [README_RU.md](README_RU.md).*

Open-source mods for **The Chronicles of Myrtana: Archolos**, built with [Union API](https://github.com/gothicuef/union-api) and [Gothic API](https://github.com/gothicuef/gothic-api). Every mod is a `System\Autorun\<Mod>.dll` plugin: no new game needed, nothing written to savegames.

**Developed with the help of Claude Sonnet 5.6** (Anthropic AI model): reverse engineering, code, tests and texts were produced in AI-assisted sessions.

> **No warranty.** The author has checked the mods only in the author's own game. Bugs are possible, and the mods
> have not been tested on other people's setups. Make a save before installing.
>
> **No support.** The author made these mods for personal use and will not maintain or update them for others.
> If they are useful to you, use them however you like.

## Mods

### Quality of life

| Mod | What it does | Version |
|-----|--------------|---------|
| [EscEndDialog](EscEndDialog/package/README.md) | **ESC ends the conversation** (in a submenu: the back entry), exactly like Enter. | 1.0.1 |

## Download and install

Ready-to-use archives are on the [Releases](../../releases) page:

- `<Mod>-<version>.zip`: everything: manual install (`Manual\`), readmes in English and Russian, full source, checksums;
- `<Mod>-<version>-manual.zip`: only the game files (`System\Autorun\`), to unpack straight into the game folder.

Each mod's README explains the settings and its log lines.

## Permissions

**Use these mods however you like, without asking:** include them in mod packs, re-upload, translate, change them, take code for your own mods, fork the repository. Credit is welcome but not required.
The only condition comes from the GPL licence: if you publish a **changed DLL**, publish its source code as well (GPL-3.0-or-later).

## Building

Requirements: Visual Studio 2022 Build Tools (MSVC, x86), CMake, Git, PowerShell 5.1.

```powershell
git config core.hooksPath .githooks                                  # tests before every commit
powershell -ExecutionPolicy Bypass -File tools\check.ps1             # libraries, build, all tests
powershell -ExecutionPolicy Bypass -File tools\Build-ModRelease.ps1  # release archives in dist\
```

A pull request to `main` is built and tested by GitHub Actions, then merged; every new mod version gets a release. New mod: `tools\new-mod.ps1 -Name Name`.

## Repository layout

```
<Mod>\mod\        DLL source and Version.h
<Mod>\tests\      unit tests and notes on checking in game
<Mod>\package\    readmes, changelog, development notes, build-release.ps1
cmake\            shared build rules
tools\            get-sdk.ps1, check.ps1, Build-ModRelease.ps1, Test-Release.ps1, releases.ps1, releases-test.ps1, new-mod.ps1
```

## License

GPL-3.0-or-later (see [LICENSE](LICENSE)). Third-party libraries: [THIRD-PARTY-NOTICES.txt](THIRD-PARTY-NOTICES.txt).
The Chronicles of Myrtana: Archolos © The Modders; Gothic II © Piranha Bytes / THQ Nordic. These are unofficial fan modifications and contain no game files.
