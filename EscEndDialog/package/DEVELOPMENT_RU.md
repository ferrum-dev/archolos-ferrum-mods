# EscEndDialog: как устроен и как собрать

*English version: [DEVELOPMENT.md](DEVELOPMENT.md).*

## Какая игра

`Gothic2.exe` от Gothic II NotR 2.6 fix из состава «Архолоса» (SHA-256 `0655b4811e008a353ce372fde463ef00b6101f3e89be850e2f14980140447c7f`). Адреса взяты из открытых заголовков Gothic API.

## Как игра обрабатывает меню

Клавиши получает `zCViewDialogChoice::HandleEvent` (`0x0068EBA0`). Enter помечает окно готовым, и `oCInformationManager::Update` выполняет выбранную строку через `OnInfo` или `OnChoice`. ESC там не обрабатывается. `this` в этом методе указывает на базу `zCInputCallback`, на `0xEC` байт внутрь окна.

## Что делает мод

1. Перехватывает `HandleEvent` и смотрит только на ESC в окне выбора менеджера диалогов.
2. Собирает пункты теми же вызовами, что `oCInformationManager::CollectInfos`, а в подменю из `oCInfo::listChoices`.
3. `escenddialog::Decide` (`mod\EscEndDialogLogic.h`) ищет `DIALOG_ENDE`, затем `DIALOG_BACK`.
4. Выделяет эту строку и передаёт исходной функции Enter.

## Сборка

```powershell
tools\check.ps1                              # библиотеки, сборка, тесты
EscEndDialog\package\build-release.ps1       # архивы релиза в dist\
```
