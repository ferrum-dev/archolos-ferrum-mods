# ESC in dialogues (EscEndDialog) for The Chronicles of Myrtana: Archolos

**Version 1.0.1** · author: ferrum.dev · developed with the help of Claude Sonnet 5.6 (Anthropic) · GPL-3.0-or-later

*Русская версия: [README_RU.md](README_RU.md).*

In the dialogue menu ESC now **chooses the end entry** and closes the conversation, the same way Enter on that entry does.

| Without the mod | With the mod |
|---|---|
| You have to move to the end entry and confirm it | ESC: the conversation closes |
| Submenu (training, answer options) | ESC: the back entry (the end entry if there is one) |
| A menu without such an entry, a spoken line, outside dialogues | unchanged |

## Features

- The entry runs through the game's own path, so its script runs as usual.
- Entries are recognised by the game's own strings (`DIALOG_ENDE`, `DIALOG_BACK`), not by hardcoded text.
- Nothing is written to savegames; install and remove at any time.

## Requirements

The Chronicles of Myrtana: Archolos (Gothic II NotR 2.6 fix engine, Union included). On another engine the mod hooks nothing.

## Install

Unpack `EscEndDialog-<version>-manual.zip` into the game folder (where the `System` folder is) while the game is closed. The result is `System\Autorun\EscEndDialog.dll`. To uninstall, delete that file.

## Settings

Optional, in `System\Gothic.ini`, applied after a game restart:

```ini
[ESCENDDIALOG]
Enabled=1        ; 0: the mod does nothing
EscInSubmenu=1   ; 0: in a submenu ESC only highlights the back entry
```

## If something is wrong: EscEndDialog.log

`System\EscEndDialog.log` is rewritten on every game start.

| Line | Meaning |
|---|---|
| no file, or it is from an earlier run | the DLL did not load: check the folder and your antivirus |
| `...: Gothic II NotR 2.6, hooking the dialogue menu` | the mod is loaded |
| `...: another engine, nothing hooked` | another game version, the mod is off |
| `ESC: mode ..: End` / `Back` | what ESC found |
| `ESC: accepted` | the entry was chosen |
| `ESC: the menu ignored Enter` | the menu was not ready yet, press ESC again |
| `no exit entry` / `row count differs` | ESC was passed to the game |

## Compatibility and known limitations

- Confirmed in game by the author with Russian text (December 2026, version 1.0.1: the main list of topics and a teacher's submenu). Other languages have not been tried.
- Rare exit entries with their own text instead of the standard end string are not chosen.
- If Enter is bound to scrolling the list up or down, ESC scrolls instead of choosing.
- One function is hooked (`zCViewDialogChoice::HandleEvent`); another mod that changes it may conflict.

## Antivirus

The mod is a DLL that hooks a game function, as many Union plugins do. Some antivirus programs treat this as suspicious. The full source is attached; checksums are in `SHA256SUMS.txt`.

## Permissions

**Use the mod however you like, without asking:** include it in mod packs, re-upload, translate, change it, take code for your own mods. Credit is welcome but not required. The only condition comes from the GPL: if you publish a **changed DLL**, publish its source code as well (GPL-3.0-or-later).

## License and credits

- GNU GPL v3.0 or later (`LICENSE`).
- [Union API](https://github.com/gothicuef/union-api) and [Gothic API](https://github.com/gothicuef/gothic-api); third-party libraries: `THIRD-PARTY-NOTICES.txt`.
- The Chronicles of Myrtana: Archolos © The Modders; Gothic II © Piranha Bytes / THQ Nordic. This is an unofficial fan modification with no game files.
