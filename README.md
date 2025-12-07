# Blowfish - Утилита Шифрования Файлов

Консольная утилита для шифрования и дешифрования файлов с использованием алгоритма Blowfish.
Основана на реализации Paul Kocher из книги Брюса Шнайера "Прикладная криптография".

## 📋 Возможности

- ✅ Шифрование и дешифрование файлов любого размера
- ✅ Режим CBC (Cipher Block Chaining) для повышенной безопасности
- ✅ Автоматическая генерация IV (Initialization Vector)
- ✅ Поддержка паролей до 56 байт (448 бит)
- ✅ PKCS#7 padding для корректной обработки файлов любого размера
- ✅ Встроенный self-test для проверки корректности работы
- ✅ Простой CLI интерфейс

## 🔧 Требования

### Windows:
- **MinGW/GCC** (рекомендуется) или
- **Microsoft Visual C++ (MSVC)**
- Make (входит в MinGW или можно установить отдельно)

### Установка MinGW (если не установлен):
1. Скачайте [MinGW-w64](https://www.mingw-w64.org/)
2. Или используйте [MSYS2](https://www.msys2.org/):
   ```bash
   pacman -S mingw-w64-x86_64-gcc make
   ```

## 🚀 Компиляция

### Способ 1: Использование Makefile (рекомендуется)

```bash
# Компиляция с GCC/MinGW (по умолчанию)
make

# Компиляция с MSVC (отредактируйте Makefile, раскомментируйте CC = cl)
make
```

### Способ 2: Ручная компиляция

С GCC/MinGW:
```bash
gcc -Wall -O2 -o blowfish.exe Main.c Blowfish.c
```

С MSVC:
```cmd
cl /O2 /Fe:blowfish.exe Main.c Blowfish.c
```

## 📖 Использование

### Базовый синтаксис

```bash
blowfish.exe [опции]
```

### Опции

| Опция | Описание |
|-------|----------|
| `-e` | Режим шифрования |
| `-d` | Режим дешифрования |
| `-t` | Режим тестирования (self-test) |
| `-i <файл>` | Входной файл |
| `-o <файл>` | Выходной файл |
| `-k <пароль>` | Пароль для шифрования (макс. 56 байт) |
| `-h, --help` | Показать справку |

### Примеры использования

#### 1. Шифрование файла

```bash
blowfish.exe -e -i document.txt -o document.enc -k MySecretPassword123
```

#### 2. Дешифрование файла

```bash
blowfish.exe -d -i document.enc -o document_decrypted.txt -k MySecretPassword123
```

#### 3. Запуск self-test

```bash
blowfish.exe -t
```

#### 4. Показать справку

```bash
blowfish.exe -h
```

### Работа с бинарными файлами

Утилита работает с файлами любого типа:

```bash
# Шифрование изображения
blowfish.exe -e -i photo.jpg -o photo.jpg.enc -k SecurePass

# Дешифрование изображения
blowfish.exe -d -i photo.jpg.enc -o photo_decrypted.jpg -k SecurePass

# Шифрование архива
blowfish.exe -e -i backup.zip -o backup.zip.enc -k ArchivePassword
```

## 🔐 О безопасности

### Алгоритм Blowfish

- **Размер блока**: 64 бита (8 байт)
- **Размер ключа**: от 32 до 448 бит (4-56 байт)
- **Режим работы**: CBC (Cipher Block Chaining)
- **Padding**: PKCS#7

### Рекомендации по паролям

1. ✅ **Используйте длинные пароли** (минимум 12-16 символов)
2. ✅ **Комбинируйте**: буквы (A-Z, a-z), цифры (0-9), спецсимволы (!@#$%^&*)
3. ✅ **Избегайте**: словарных слов, дат рождения, простых последовательностей
4. ❌ **НЕ используйте**: один и тот же пароль для разных файлов

### Примеры надежных паролей

```
Хороший пароль:    MyD0g$N@meIs_B0bby!2024
Плохой пароль:     password123
```

## 🧪 Тестирование

Запустите встроенный тест для проверки корректности реализации:

```bash
make test
# или
blowfish.exe -t
```

Ожидаемый вывод:
```
=== Running Blowfish Self-Test ===

✓ Self-test PASSED
  Algorithm is working correctly!
```

## 📝 Технические детали

### Структура зашифрованного файла

```
[8 байт IV][Зашифрованные данные с padding]
```

- **IV (Initialization Vector)**: 8 случайных байт, генерируются при каждом шифровании
- **Padding**: PKCS#7 - добавляется к последнему блоку для выравнивания

### Режим CBC (Cipher Block Chaining)

CBC режим обеспечивает:
- Одинаковые блоки plaintext шифруются в разные блоки ciphertext
- Более высокую криптостойкость по сравнению с ECB
- Защиту от атак с известным plaintext

## 📂 Структура проекта

```
BFSH-KOC/
├── Blowfish.h          # Заголовочный файл (оригинал)
├── Blowfish.c          # Реализация алгоритма (оригинал)
├── Main.c              # CLI утилита (расширенная)
├── Makefile            # Скрипт сборки
├── README.md           # Этот файл
└── blowfish.exe        # Скомпилированная утилита
```

## 🔍 Примеры работы

### Полный workflow шифрования

```bash
# 1. Создаем тестовый файл
echo "Секретное сообщение!" > secret.txt

# 2. Шифруем файл
blowfish.exe -e -i secret.txt -o secret.enc -k SuperSecret123!

# 3. Проверяем, что файл зашифрован (должна быть абракадабра)
type secret.enc

# 4. Дешифруем файл
blowfish.exe -d -i secret.enc -o secret_restored.txt -k SuperSecret123!

# 5. Проверяем восстановленный файл
type secret_restored.txt
```

### Пакетная обработка файлов (PowerShell)

```powershell
# Зашифровать все .txt файлы в папке
Get-ChildItem *.txt | ForEach-Object {
    blowfish.exe -e -i $_.Name -o "$($_.Name).enc" -k MyPassword
}

# Дешифровать все .enc файлы
Get-ChildItem *.enc | ForEach-Object {
    $original = $_.Name -replace '.enc$', ''
    blowfish.exe -d -i $_.Name -o "decrypted_$original" -k MyPassword
}
```

## ⚠️ Важные замечания

1. **Сохраняйте пароль!** Без пароля восстановить данные невозможно
2. **Пароль не хранится** в зашифрованном файле - запомните или запишите его
3. **Неправильный пароль** приведет к получению "мусора" при дешифровании
4. **Blowfish** - проверенный алгоритм, но для новых проектов рекомендуется AES
5. **Не используйте** для критически важных данных без дополнительных мер защиты

## 🐛 Устранение неполадок

### Ошибка: "Cannot open input file"
- Проверьте, что файл существует
- Проверьте права доступа к файлу
- Убедитесь, что путь указан правильно

### Ошибка: "Cannot create output file"
- Проверьте права на запись в папку
- Проверьте наличие свободного места на диске
- Убедитесь, что файл не открыт в другой программе

### После дешифрования файл поврежден
- Проверьте, что используете **тот же пароль**, что и при шифровании
- Убедитесь, что зашифрованный файл не был изменен
- Проверьте, что файл был зашифрован этой же утилитой

## 📚 Ссылки

- [Bruce Schneier - Applied Cryptography](https://www.schneier.com/books/applied-cryptography/)
- [Blowfish Algorithm](https://www.schneier.com/academic/blowfish/)
- [Paul Kocher - Original Implementation](https://www.schneier.com/academic/archives/1994/09/description-of-a-new.html)

## 📄 Лицензия

Основано на публичной реализации Paul Kocher (1997) из книги "Applied Cryptography" Брюса Шнайера.
Алгоритм Blowfish является общедоступным (public domain).

## 👨‍💻 Автор оригинальной реализации

- **Paul Kocher** (pck@netcom.com)
- **Date**: 1997
- **Source**: Bruce Schneier's "Applied Cryptography"

## 🎯 CLI утилита расширена с добавлением

- Полноценный CLI интерфейс
- Работа с файлами любого размера
- CBC режим вместо ECB
- Автоматический padding
- Обработка ошибок
- Подробная документация

---

**Приятного использования! 🔒**

*Для вопросов и предложений создавайте Issues в репозитории.*

