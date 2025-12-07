# Примеры использования Blowfish CLI

## 🎯 Базовые операции

### 1. Запуск встроенного теста

```cmd
blowfish.exe -t
```

**Ожидаемый результат:**
```
=== Running Blowfish Self-Test ===

✓ Self-test PASSED
  Algorithm is working correctly!
```

---

### 2. Шифрование текстового файла

```cmd
blowfish.exe -e -i document.txt -o document.enc -k MySecretPassword
```

**Что происходит:**
- Читается `document.txt`
- Шифруется с паролем `MySecretPassword`
- Сохраняется как `document.enc`

---

### 3. Дешифрование файла

```cmd
blowfish.exe -d -i document.enc -o document_restored.txt -k MySecretPassword
```

**Важно:** Используйте тот же пароль, что и при шифровании!

---

## 📁 Работа с различными типами файлов

### Шифрование изображения

```cmd
blowfish.exe -e -i photo.jpg -o photo.jpg.enc -k ImagePassword123
```

### Дешифрование изображения

```cmd
blowfish.exe -d -i photo.jpg.enc -o photo_decrypted.jpg -k ImagePassword123
```

---

### Шифрование архива

```cmd
blowfish.exe -e -i backup.zip -o backup.zip.enc -k ArchiveSecure!2024
```

### Дешифрование архива

```cmd
blowfish.exe -d -i backup.zip.enc -o backup_restored.zip -k ArchiveSecure!2024
```

---

### Шифрование PDF

```cmd
blowfish.exe -e -i report.pdf -o report.pdf.enc -k PDFPassword456
```

---

## 🔄 Пакетная обработка (PowerShell)

### Зашифровать все .txt файлы в текущей папке

```powershell
Get-ChildItem *.txt | ForEach-Object {
    Write-Host "Encrypting $($_.Name)..."
    .\blowfish.exe -e -i $_.Name -o "$($_.Name).enc" -k "BatchPassword123"
}
```

---

### Дешифровать все .enc файлы

```powershell
Get-ChildItem *.enc | ForEach-Object {
    $original = $_.Name -replace '.enc$', ''
    Write-Host "Decrypting $($_.Name) -> $original..."
    .\blowfish.exe -d -i $_.Name -o "decrypted_$original" -k "BatchPassword123"
}
```

---

### Зашифровать все файлы определенного типа

```powershell
# Все изображения
Get-ChildItem *.jpg, *.png | ForEach-Object {
    .\blowfish.exe -e -i $_.Name -o "$($_.Name).enc" -k "ImagesPass"
}

# Все документы
Get-ChildItem *.doc, *.docx, *.pdf | ForEach-Object {
    .\blowfish.exe -e -i $_.Name -o "$($_.Name).enc" -k "DocsPass"
}
```

---

## 🎬 Полный workflow: шифрование -> проверка -> дешифрование

```cmd
REM 1. Создаем тестовый файл
echo Секретная информация > secret.txt

REM 2. Просматриваем оригинал
type secret.txt

REM 3. Шифруем
blowfish.exe -e -i secret.txt -o secret.enc -k TestPassword123

REM 4. Пробуем прочитать зашифрованный файл (должен быть "мусор")
type secret.enc

REM 5. Дешифруем
blowfish.exe -d -i secret.enc -o secret_restored.txt -k TestPassword123

REM 6. Проверяем восстановленный файл
type secret_restored.txt

REM 7. Сравниваем файлы
fc /b secret.txt secret_restored.txt
```

**Ожидаемый результат последней команды:**
```
Сравнение файлов secret.txt и SECRET_RESTORED.TXT
FC: различия не найдены
```

---

## 🛡️ Безопасные практики

### ✅ ПРАВИЛЬНО

```cmd
REM Используйте длинные, сложные пароли
blowfish.exe -e -i data.txt -o data.enc -k "Str0ng!P@ssw0rd_2024_#Secure"

REM Разные пароли для разных файлов
blowfish.exe -e -i personal.txt -o personal.enc -k "Personal_Pass_98!"
blowfish.exe -e -i work.txt -o work.enc -k "Work_Pass_76@"
```

### ❌ НЕПРАВИЛЬНО

```cmd
REM Слабый пароль
blowfish.exe -e -i data.txt -o data.enc -k "123"

REM Один пароль для всего
blowfish.exe -e -i file1.txt -o file1.enc -k "password"
blowfish.exe -e -i file2.txt -o file2.enc -k "password"
blowfish.exe -e -i file3.txt -o file3.enc -k "password"
```

---

## 🔍 Проверка целостности

### Сравнение оригинала и дешифрованного файла

```cmd
REM Бинарное сравнение (Windows)
fc /b original.txt decrypted.txt

REM Если файлы идентичны:
FC: различия не найдены
```

### PowerShell способ

```powershell
# Получить хэш-сумму оригинала
$hash1 = Get-FileHash original.txt -Algorithm SHA256

# Шифруем и дешифруем
.\blowfish.exe -e -i original.txt -o temp.enc -k "TestPass"
.\blowfish.exe -d -i temp.enc -o restored.txt -k "TestPass"

# Получить хэш-сумму восстановленного
$hash2 = Get-FileHash restored.txt -Algorithm SHA256

# Сравнить
if ($hash1.Hash -eq $hash2.Hash) {
    Write-Host "✓ Файлы идентичны!" -ForegroundColor Green
} else {
    Write-Host "✗ Файлы различаются!" -ForegroundColor Red
}

# Очистка
Remove-Item temp.enc, restored.txt
```

---

## 📊 Работа с большими файлами

### Шифрование видео

```cmd
blowfish.exe -e -i movie.mp4 -o movie.mp4.enc -k "VideoPassword!2024"
```

**Примечание:** Утилита обрабатывает файлы порциями (8192 байт), поэтому работает эффективно даже с большими файлами.

---

### Шифрование базы данных

```cmd
blowfish.exe -e -i database.db -o database.db.enc -k "DB_Secure_Pass#2024"
```

---

## 🚨 Что делать, если забыли пароль?

К сожалению, **восстановить данные невозможно**. Blowfish - это криптографически стойкий алгоритм.

**Рекомендации:**
1. Храните пароли в надежном месте (менеджер паролей)
2. Делайте резервные копии незашифрованных файлов
3. Для критически важных данных используйте систему восстановления паролей

---

## 🎨 Использование batch-скриптов

### С интерактивным вводом пароля

#### Шифрование (encrypt.bat)

```cmd
encrypt.bat mydocument.txt
```

Скрипт попросит ввести пароль в интерактивном режиме.

#### Дешифрование (decrypt.bat)

```cmd
decrypt.bat mydocument.txt.enc
```

---

## 📋 Автоматизация резервного копирования

### Скрипт ежедневного бэкапа (PowerShell)

```powershell
# backup-script.ps1
$date = Get-Date -Format "yyyy-MM-dd"
$backupDir = "C:\Backups\$date"
$password = "BackupPass_$(Get-Date -Format 'yyyyMMdd')"

# Создаем папку для бэкапа
New-Item -ItemType Directory -Force -Path $backupDir

# Копируем и шифруем важные файлы
Get-ChildItem "C:\Important\*.txt" | ForEach-Object {
    $encrypted = Join-Path $backupDir "$($_.Name).enc"
    Write-Host "Backing up $($_.Name)..."
    .\blowfish.exe -e -i $_.FullName -o $encrypted -k $password
}

Write-Host "Backup completed! Files saved to: $backupDir"
Write-Host "Password for this backup: $password"
```

Запуск:
```cmd
powershell -ExecutionPolicy Bypass -File backup-script.ps1
```

---

## 🔧 Интеграция с другими инструментами

### Шифрование вывода команды

```cmd
REM Экспорт списка файлов и шифрование
dir /s > filelist.txt
blowfish.exe -e -i filelist.txt -o filelist.enc -k "ListPass"
del filelist.txt
```

### Шифрование логов

```cmd
REM Собираем системную информацию
systeminfo > sysinfo.txt
blowfish.exe -e -i sysinfo.txt -o sysinfo.enc -k "SysPass"
del sysinfo.txt
```

---

## 📈 Проверка производительности

### Замер времени шифрования (PowerShell)

```powershell
# Создаем тестовый файл 10 МБ
$testFile = "testfile.bin"
$bytes = New-Object byte[] (10MB)
(New-Object Random).NextBytes($bytes)
[IO.File]::WriteAllBytes($testFile, $bytes)

# Замеряем время шифрования
Measure-Command {
    .\blowfish.exe -e -i $testFile -o "$testFile.enc" -k "TestPass"
}

# Замеряем время дешифрования
Measure-Command {
    .\blowfish.exe -d -i "$testFile.enc" -o "$testFile.dec" -k "TestPass"
}

# Очистка
Remove-Item $testFile, "$testFile.enc", "$testFile.dec"
```

---

## 💡 Полезные советы

### 1. Проверка перед шифрованием

```cmd
REM Проверить, что файл не пустой
if exist myfile.txt (
    for %%A in (myfile.txt) do if %%~zA GTR 0 (
        blowfish.exe -e -i myfile.txt -o myfile.enc -k "Pass"
    ) else (
        echo File is empty!
    )
)
```

### 2. Автоматическое удаление оригинала после шифрования

```cmd
blowfish.exe -e -i sensitive.txt -o sensitive.enc -k "Pass"
if %ERRORLEVEL% EQU 0 (
    del sensitive.txt
    echo Original file deleted. Only encrypted version remains.
)
```

### 3. Создание зашифрованного архива

```cmd
REM Сначала создаем ZIP
tar -a -c -f backup.zip *.txt

REM Затем шифруем архив
blowfish.exe -e -i backup.zip -o backup.zip.enc -k "ArchivePass"

REM Удаляем незашифрованный архив
del backup.zip
```

---

## 📖 Дополнительные ресурсы

- README.md - полная документация
- [Официальная страница Blowfish](https://www.schneier.com/academic/blowfish/)
- [Applied Cryptography - Bruce Schneier](https://www.schneier.com/books/applied-cryptography/)

---

**Удачи в защите ваших данных! 🔒**

