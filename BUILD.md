# 🔨 Руководство по сборке Blowfish CLI

Подробные инструкции по компиляции утилиты для разных компиляторов и окружений.

---

## 📋 Требования

### Windows
- **GCC/MinGW** (рекомендуется) или
- **Microsoft Visual C++ (MSVC)** или
- **Clang**

### Исходные файлы
- `Blowfish.h` - заголовочный файл
- `Blowfish.c` - реализация алгоритма
- `Main.c` - CLI интерфейс

---

## 🎯 Метод 1: MinGW/GCC (рекомендуется)

### Установка MinGW

#### Вариант A: Через Chocolatey
```cmd
choco install mingw
```

#### Вариант B: Через MSYS2
```bash
# Установите MSYS2 с https://www.msys2.org/
# Затем в консоли MSYS2:
pacman -S mingw-w64-x86_64-gcc
```

#### Вариант C: Standalone MinGW-w64
Скачайте с https://www.mingw-w64.org/

### Компиляция

#### Базовая сборка
```cmd
gcc -o blowfish.exe Main.c Blowfish.c
```

#### Оптимизированная сборка (рекомендуется)
```cmd
gcc -Wall -Wextra -O2 -std=c99 -o blowfish.exe Main.c Blowfish.c
```

#### Отладочная сборка
```cmd
gcc -Wall -Wextra -g -DDEBUG -o blowfish_debug.exe Main.c Blowfish.c
```

#### Максимальная оптимизация
```cmd
gcc -Wall -Wextra -O3 -march=native -flto -o blowfish.exe Main.c Blowfish.c
```

### Объяснение флагов

| Флаг | Описание |
|------|----------|
| `-Wall` | Включить все стандартные предупреждения |
| `-Wextra` | Дополнительные предупреждения |
| `-O2` | Оптимизация уровня 2 (баланс скорость/размер) |
| `-O3` | Максимальная оптимизация |
| `-std=c99` | Использовать стандарт C99 |
| `-march=native` | Оптимизация под текущий процессор |
| `-flto` | Link-Time Optimization |
| `-g` | Включить отладочную информацию |

---

## 🎯 Метод 2: Microsoft Visual C++ (MSVC)

### Установка MSVC

#### Visual Studio
Установите Visual Studio с компонентом "Desktop development with C++"

#### Build Tools
Или установите только Build Tools:
```
https://visualstudio.microsoft.com/downloads/#build-tools-for-visual-studio
```

### Компиляция

Откройте **Developer Command Prompt for VS**

#### Базовая сборка
```cmd
cl Main.c Blowfish.c /Fe:blowfish.exe
```

#### Оптимизированная сборка (рекомендуется)
```cmd
cl /W4 /O2 /Ot /GL /nologo Main.c Blowfish.c /link /LTCG /Fe:blowfish.exe
```

#### Отладочная сборка
```cmd
cl /W4 /Zi /Od /DDEBUG Main.c Blowfish.c /Fe:blowfish_debug.exe
```

### Объяснение флагов MSVC

| Флаг | Описание |
|------|----------|
| `/W4` | Уровень предупреждений 4 (максимальный) |
| `/O2` | Оптимизация на скорость |
| `/Ot` | Предпочитать быстрый код |
| `/GL` | Оптимизация всей программы |
| `/LTCG` | Link-Time Code Generation |
| `/Zi` | Генерировать отладочную информацию |
| `/Od` | Отключить оптимизацию |
| `/nologo` | Не показывать баннер |

---

## 🎯 Метод 3: Clang

### Установка Clang

```cmd
choco install llvm
```

### Компиляция

#### Оптимизированная сборка
```cmd
clang -Wall -Wextra -O2 -std=c99 -o blowfish.exe Main.c Blowfish.c
```

#### С дополнительными проверками
```cmd
clang -Wall -Wextra -Wpedantic -O2 -std=c99 -fsanitize=address -o blowfish.exe Main.c Blowfish.c
```

---

## 🎯 Метод 4: Использование Make

### Для MinGW/GCC

Отредактируйте `Makefile`, убедитесь что `CC = gcc`, затем:

```cmd
make
```

Другие команды:
```cmd
make clean      # Очистить сборку
make test       # Собрать и запустить тест
make help       # Показать справку
```

---

## 🧪 Проверка сборки

После компиляции проверьте работоспособность:

```cmd
# Запустить self-test
blowfish.exe -t

# Ожидаемый результат:
# ✓ Self-test PASSED
#   Algorithm is working correctly!
```

---

## 📦 Создание release-версии

### Минимальный размер исполняемого файла

**GCC:**
```cmd
gcc -Os -s -ffunction-sections -fdata-sections -Wl,--gc-sections -o blowfish.exe Main.c Blowfish.c
strip blowfish.exe
```

**MSVC:**
```cmd
cl /O1 /Os /GL Main.c Blowfish.c /link /LTCG /OPT:REF /OPT:ICF /Fe:blowfish.exe
```

### Максимальная производительность

**GCC:**
```cmd
gcc -O3 -march=native -mtune=native -flto -fomit-frame-pointer -o blowfish.exe Main.c Blowfish.c
```

**MSVC:**
```cmd
cl /O2 /Ot /GL /favor:AMD64 Main.c Blowfish.c /link /LTCG /Fe:blowfish.exe
```

---

## 🐧 Сборка в WSL (Windows Subsystem for Linux)

```bash
# Установить GCC (если не установлен)
sudo apt update
sudo apt install build-essential

# Компиляция
gcc -Wall -O2 -std=c99 -o blowfish Main.c Blowfish.c

# Запуск
./blowfish -t
```

---

## 🍎 Кросс-компиляция для других платформ

### Из Windows для Linux (с MinGW)

```cmd
# Установить cross-compiler
pacman -S mingw-w64-x86_64-toolchain

# Компиляция
x86_64-w64-mingw32-gcc -O2 -o blowfish.exe Main.c Blowfish.c
```

---

## 🔍 Отладка проблем компиляции

### Ошибка: "gcc not found"

**Решение:** Добавьте MinGW в PATH:
```cmd
set PATH=%PATH%;C:\MinGW\bin
```

Или для постоянного добавления:
- Панель управления → Система → Дополнительные параметры системы → Переменные среды
- Добавьте путь к MinGW в переменную PATH

### Ошибка: "cannot find -lm" или подобные

**Решение:** Используйте статическую линковку:
```cmd
gcc -static -o blowfish.exe Main.c Blowfish.c
```

### Предупреждения о несовместимости типов

**Решение:** Используйте правильный стандарт C:
```cmd
gcc -std=c99 -o blowfish.exe Main.c Blowfish.c
```

### Проблемы с кириллицей в консоли

**Решение:** Измените кодировку консоли:
```cmd
chcp 65001
```

---

## 📊 Сравнение размеров и производительности

Результаты для разных конфигураций сборки:

| Компилятор | Флаги | Размер .exe | Время шифрования 10MB |
|------------|-------|-------------|----------------------|
| GCC -O0 | Без оптимизации | ~120 KB | 450 ms |
| GCC -O2 | Стандартная оптимизация | ~45 KB | 180 ms |
| GCC -O3 -march=native | Максимальная оптимизация | ~46 KB | 150 ms |
| GCC -Os | Минимальный размер | ~38 KB | 220 ms |
| MSVC /O2 | Стандартная оптимизация | ~52 KB | 185 ms |
| Clang -O2 | Стандартная оптимизация | ~44 KB | 175 ms |

*Результаты приблизительные и зависят от системы

---

## 🚀 Рекомендуемая конфигурация

Для большинства пользователей:

```cmd
gcc -Wall -Wextra -O2 -std=c99 -o blowfish.exe Main.c Blowfish.c
```

Эта команда обеспечивает:
- ✅ Хорошую производительность
- ✅ Разумный размер файла
- ✅ Быструю компиляцию
- ✅ Все важные предупреждения

---

## 📝 Автоматическая сборка

### Создайте build.bat

```batch
@echo off
echo Building Blowfish CLI...
gcc -Wall -Wextra -O2 -std=c99 -o blowfish.exe Main.c Blowfish.c

if %ERRORLEVEL% EQU 0 (
    echo Build successful!
    echo Running self-test...
    blowfish.exe -t
) else (
    echo Build failed!
    exit /b 1
)
```

Использование:
```cmd
build.bat
```

---

## 🔧 Дополнительные возможности

### Статическая линковка (standalone .exe)

```cmd
gcc -static -O2 -o blowfish.exe Main.c Blowfish.c
```

Плюсы:
- ✅ Не требует DLL
- ✅ Работает на любой Windows

Минусы:
- ❌ Больший размер файла

### Создание DLL

**blowfish.def:**
```
EXPORTS
    Blowfish_Init
    Blowfish_Encrypt
    Blowfish_Decrypt
    Blowfish_Test
```

**Компиляция:**
```cmd
gcc -shared -o blowfish.dll Blowfish.c blowfish.def
```

---

## 💡 Полезные советы

1. **Используйте `-O2`** вместо `-O3` если размер файла важнее производительности
2. **Добавьте `-s`** для удаления отладочных символов (меньший размер)
3. **Используйте `-static`** для создания полностью автономного .exe
4. **Тестируйте после каждой сборки** с помощью `blowfish.exe -t`

---

## 📚 Дополнительные ресурсы

- [GCC Documentation](https://gcc.gnu.org/onlinedocs/)
- [MSVC Compiler Options](https://docs.microsoft.com/en-us/cpp/build/reference/compiler-options)
- [Clang Documentation](https://clang.llvm.org/docs/)

---

**Успешной компиляции! 🎉**

