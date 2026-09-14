# CliX

Настольное приложение учёта салона на **Qt Widgets + SQLite**: журнал записей, сотрудники, касса, зарплата и расчёт выплат.

## Что лежит в двух исходных архивах

| Архив | Что внутри |
|---|---|
| `CliX-app.zip` | **Исходники** (этот репозиторий). Их и нужно заливать на GitHub. |
| `CliX.zip` | Старая **Windows-сборка** + мусор компиляции (`.o`, `moc_*`, `Makefile`). На GitHub целиком не класть. |

Готовый к запуску набор из старой сборки лежит отдельно: `CliX-windows.zip`.  
Это **не** сборка из текущего кода: exe от октября 2025, исходники — от сентября 2026 (другая оболочка окон).

## Демо-вход

После первого запуска создаётся локальная база `clix_database.db` рядом с программой.

- почта: `owner@company.com`
- пароль: `owner123`

## Как собрать exe на своём компьютере (Windows)

1. Установите [Qt 5.15](https://www.qt.io/download-qt-installer) с компонентами:
   - MinGW 8.1 64-bit (или MSVC, если собираете им)
   - Qt Charts не нужен
   - модули: `qtbase` (Widgets, SQL)
2. Откройте `CliX.pro` в **Qt Creator**.
3. Выберите kit Desktop Qt 5.15 MinGW 64-bit, режим **Release**.
4. Соберите проект (молоток / Ctrl+B).
5. Рядом с `CliX.exe` выполните деплой зависимостей:

```bat
windeployqt --release CliX.exe
```

6. В папку к exe должны попасть `Qt5*.dll`, `platforms\qwindows.dll`, `sqldrivers\qsqlite.dll` и прочие плагины. Без них чужой ПК программу не запустит.
7. Эту папку упакуйте в zip и приложите к **GitHub Release**. В git её не коммитьте.

## Что заливать на GitHub

В репозиторий:

- исходники из этой папки (`*.cpp`, `*.h`, `CliX.pro`, `icons/`)
- `README.md`, `.gitignore`

Не заливать:

- `CliX.exe`, `*.dll`, папки `platforms`, `imageformats`, `sqldrivers`
- объектники `*.o`, `moc_*`, `Makefile*`, `clix_database.db`

Готовый exe — во вкладке **Releases** репозитория (кнопка *Create a new release* → прикрепить `CliX-windows.zip`).

## Быстрый старт с Git

```bat
cd CliX
git init
git add .
git commit -m "Initial commit: CliX salon desktop app"
git branch -M main
git remote add origin https://github.com/ВАШ_ЛОГИН/CliX.git
git push -u origin main
```

Репозиторий на сайте создайте заранее (без README, чтобы не было конфликта).

## Автосборка exe на GitHub

В `.github/workflows/build-windows.yml` есть workflow: при ручном запуске или при теге `v*` Actions собирает Release-сборку и кладёт zip в артефакты job.

Вкладка **Actions** → *Build Windows exe* → *Run workflow*.  
Скачать zip можно из артефактов прогона, затем прикрепить к Release.

## Стек

- C++17, Qt 5 Widgets + Qt SQL
- SQLite (`clix_database.db`)
- Роли: владелец / администратор / мастер (через коды приглашения)
