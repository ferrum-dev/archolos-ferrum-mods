# ESC в диалогах для «Хроник Миртаны: Архолос»

Плагин Union (Gothic II NotR 2.6). ESC в меню реплик выбирает «КОНЕЦ», а в подменю «НАЗАД», так же как Enter по этому пункту. Если такого пункта нет, ESC работает как без мода.

## Установка и удаление

Скопировать `build\Release\EscEndDialog.dll` в `System\Autorun\` папки игры (при закрытой игре). Удалить мод — удалить этот файл.

## Настройки

Необязательны, в `System\Gothic.ini`:

```ini
[ESCENDDIALOG]
Enabled=1
EscInSubmenu=1   ; 0 — в подменю ESC только выделяет «НАЗАД»
```

Лог: `System\EscEndDialog.log` (появляется после первого ESC в диалоге).

## Сборка

Нужны `..\deps\union-api` (коммит ed2b9dc8, с подмодулями) и `..\deps\gothic-api` (коммит 65fb327c).

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A Win32
cmake --build build --config Release --target EscEndDialog LogicTest
ctest --test-dir build -C Release
```

Лицензия: GPL-3.0-or-later.
