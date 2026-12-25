# Mods for The Chronicles of Myrtana: Archolos

One repository for all mods (public, `ferrum-dev/archolos-ferrum-mods`). A mod is a folder with `mod\Version.h`. The layout and texts follow the user's `ferrum-dev/gothic3-ferrum-mods`: `<Mod>\mod`, `<Mod>\tests`, `<Mod>\package`. Union plugins (C++, Win32) for `Gothic2.exe` 2.6 fix.

## Language

- Talk to the user in Russian.
- Everything on GitHub is in English: commit messages, pull request titles and bodies, release notes, the repository description, documentation, code comments, this file.
- A mod's documentation is in `<Mod>\package`: `README.md` (English) with a Russian copy `README_RU.md`, and `CHANGELOG.md` (English); keep them and the root READMEs' tables up to date.

## Permission to use

All mods in this folder may be used freely for any purpose: playing, mod packs, re-uploading, translating, changing, taking code into other mods, without asking. One condition comes from GPL-3.0-or-later: whoever distributes a changed DLL provides its source under the same licence. This covers only our mods, not the game or third-party libraries. State it in every mod's README.

## Do without asking

The user allowed (2026-12-24), for every mod here: commits, pushes, pull requests, merging them, and releases.

After any change:

1. Change the code, add or update tests.
2. `tools\check.ps1` with 0 FAIL. If `<Mod>\mod` or `<Mod>\CMakeLists.txt` changed (or, for every mod, the root `CMakeLists.txt`, `cmake\` or `tools\get-sdk.ps1`) and that version is already released, raise `MOD_VERSION`, add a `CHANGELOG.md` entry (it becomes the release notes) and update the documentation.
3. Branch, commit, push, `gh pr create`. CI builds, tests, merges the pull request and releases `<Mod>-v<version>`. Do not poll CI.
4. If the game is closed, `tools\check.ps1 -Install`.

## Rules

- The repository is public (the user asked on 2026-12-25): never commit personal data, local user paths or anything not ours to publish. Do not change its visibility unless asked directly.
- Do not skip the commit check (`.githooks`); do not install when tests FAIL.
- Do not change antivirus settings. If exe files cannot be written or started (`LNK1104`, "used by another process"), that is Bitdefender: tell the user.
- Do not force-close the game or install a DLL while it runs. A copy of a replaced DLL stays in `backup\`.
- Do not delete or overwrite anything that is not ours without a copy.
- Libraries may be downloaded into `deps\` (allowed by the user); versions are pinned in `tools\get-sdk.ps1`.
- Keep engine-free logic in `mod\<Mod>Logic.h` and test it. Only a test in the game confirms that a mod works there: say so.

## Commands

```powershell
tools\check.ps1              # build everything and run the tests
tools\check.ps1 -Install     # the same, then copy the DLLs into the game
tools\new-mod.ps1 -Name Name # skeleton of a new mod
```

The game folder defaults to the standard Steam one; `ARCHOLOS_GAME_DIR` overrides it.
