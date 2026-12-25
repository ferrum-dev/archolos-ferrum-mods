# EscEndDialog: how it works and how to build it

## Which game

`Gothic2.exe` of Gothic II NotR 2.6 fix, as shipped with Archolos (SHA-256 `0655b4811e008a353ce372fde463ef00b6101f3e89be850e2f14980140447c7f`). Addresses come from the public Gothic API headers.

## How the game handles the menu

`zCViewDialogChoice::HandleEvent` (`0x0068EBA0`) receives the keys. Enter marks the view done, and `oCInformationManager::Update` then runs the selected row through `OnInfo` or `OnChoice`. ESC is not handled there. `this` in that method points to the `zCInputCallback` base, `0xEC` bytes into the view.

## What the mod does

1. Hooks `HandleEvent` and looks only at ESC in the information manager's choice view.
2. Collects the entries with the same calls as `oCInformationManager::CollectInfos`, or from `oCInfo::listChoices` in a submenu.
3. `escenddialog::Decide` (`mod\EscEndDialogLogic.h`) finds `DIALOG_ENDE`, then `DIALOG_BACK`.
4. Selects that row and passes Enter to the original function.

## Build

```powershell
tools\check.ps1                              # libraries, build, tests
EscEndDialog\package\build-release.ps1       # release archives in dist\
```
