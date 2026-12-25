# EscEndDialog: leave a dialogue with ESC

*Русская версия: [README_RU.md](README_RU.md).*

A mod for The Chronicles of Myrtana: Archolos.

| Where | What ESC does |
|---|---|
| Main list of dialogue topics | chooses the end entry, the conversation closes |
| Submenu (training, answer options) | chooses the back entry; the end entry if there is one |
| A menu without such an entry, a spoken line, outside dialogues | same as without the mod |

The entry is chosen the same way as with Enter, so its script runs as usual. Entries are recognised by the game's own strings (`DIALOG_ENDE`, `DIALOG_BACK`), not by hardcoded text.

## Install

Put `EscEndDialog.dll` into `System\Autorun\` while the game is closed. To uninstall, delete the file. Nothing is written to savegames.

## Settings

Optional, in `System\Gothic.ini`, applied after a game restart:

```ini
[ESCENDDIALOG]
Enabled=1        ; 0: the mod does nothing
EscInSubmenu=1   ; 0: in a submenu ESC only highlights the back entry
```

## Troubleshooting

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

## Known limitations

- Rare exit entries with their own text instead of the standard end string are not chosen.
- If Enter is bound to scrolling the list up or down, ESC scrolls instead of choosing.
- Confirmed in game only with Russian text and the build made before the review fixes; later changes are covered by tests.

## How it works

- `zCViewDialogChoice::HandleEvent` (`0x0068EBA0`) is hooked. `this` there points to the `zCInputCallback` base, `0xEC` bytes into the view.
- Entries are collected with the same calls as `oCInformationManager::CollectInfos`, and from `oCInfo::listChoices` in a submenu.
- `escenddialog::Decide` in `src\EscEndDialogLogic.h` makes the decision; `tests\LogicTest.cpp` checks it.

## Permissions

Use it freely for any purpose, no need to ask. Whoever distributes a changed DLL must provide the source code (GPL-3.0-or-later). No warranty.
