# EscEndDialog tests

`tools\check.ps1` runs them all; it also runs before every commit and in CI.

| Test | What it checks |
|---|---|
| `EscEndDialog.EscEndDialogLogicTest` | what ESC does for every kind of menu (`mod\EscEndDialogLogic.h`), 13 checks |
| `EscEndDialog.Load` | the built DLL loads outside the game: no missing imports, no crash at start-up |

Neither runs the game. After a change to the hook, check in game: ESC in the main list of topics, in a submenu, and in a menu without an exit entry.
