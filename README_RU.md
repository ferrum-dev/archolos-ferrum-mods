# Моды для «Архолоса» от ferrum.dev

*English version: [README.md](README.md).*

Моды с открытым исходным кодом для **«The Chronicles of Myrtana: Archolos»**, сделанные на [Union API](https://github.com/gothicuef/union-api) и [Gothic API](https://github.com/gothicuef/gothic-api). Каждый мод — плагин `System\Autorun\<Мод>.dll`: новая игра не нужна, в сохранения ничего не пишется.

**Разработано с помощью Claude Sonnet 5.6** (ИИ-модель Anthropic): исследование кода игры, программы, тесты и тексты сделаны в сессиях с ИИ.

> **Без гарантий.** Автор проверял моды только в своей игре. Возможны баги, работа у других людей не проверена.
> Перед установкой сделайте сохранение.
>
> **Без поддержки.** Автор сделал моды для себя и не будет поддерживать и обновлять их для других.
> Если они вам пригодятся, пользуйтесь как хотите.

## Моды

### Удобство

| Мод | Что делает | Версия |
|-----|------------|--------|
| [EscEndDialog](EscEndDialog/package/README_RU.md) | **ESC завершает разговор** (в подменю — «НАЗАД»), так же как Enter. | 1.0.1 |

## Скачать и установить

Готовые архивы — на странице [Releases](../../releases):

- `<Мод>-<версия>.zip`: всё: ручная установка (`Manual\`), описания на английском и русском, исходный код, контрольные суммы;
- `<Мод>-<версия>-manual.zip`: только файлы игры (`System\Autorun\`), распаковать прямо в папку игры.

Настройки и строки лога описаны в README каждого мода.

## Разрешения

**Пользуйтесь модами как угодно, не спрашивая разрешения:** включайте в сборки, выкладывайте, переводите, изменяйте, берите код в свои моды, делайте форки. Упоминание автора приветствуется, но не обязательно.
Единственное условие идёт от лицензии GPL: выкладывая **изменённую DLL**, выложите и её исходный код (GPL-3.0-or-later).

## Сборка

Нужны Visual Studio 2022 Build Tools (MSVC, x86), CMake, Git, PowerShell 5.1.

```powershell
git config core.hooksPath .githooks                                  # тесты перед каждым коммитом
powershell -ExecutionPolicy Bypass -File tools\check.ps1             # библиотеки, сборка, все тесты
powershell -ExecutionPolicy Bypass -File tools\Build-ModRelease.ps1  # архивы релиза в dist\
```

Pull request в `main` GitHub Actions собирает, проверяет и сливает; для каждой новой версии мода выходит релиз. Новый мод: `tools\new-mod.ps1 -Name Имя`.

## Структура репозитория

```
<Мод>\mod\        исходники DLL и Version.h
<Мод>\tests\      тесты и заметки о проверке в игре
<Мод>\package\    описания, история изменений, заметки разработки, build-release.ps1
cmake\            общие правила сборки
tools\            get-sdk.ps1, check.ps1, Build-ModRelease.ps1, Test-Release.ps1, releases.ps1, releases-test.ps1, new-mod.ps1
```

## Лицензия

GPL-3.0-or-later ([LICENSE](LICENSE)). Сторонние библиотеки: [THIRD-PARTY-NOTICES.txt](THIRD-PARTY-NOTICES.txt).
«Хроники Миртаны: Архолос» © The Modders; Gothic II © Piranha Bytes / THQ Nordic. Это неофициальные фанатские модификации без файлов игры.
