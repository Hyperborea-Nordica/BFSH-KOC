@echo off
REM Batch script для быстрого шифрования файлов
REM Использование: encrypt.bat <файл>

if "%~1"=="" (
    echo.
    echo ===================================
    echo Blowfish - Быстрое шифрование файла
    echo ===================================
    echo.
    echo Использование: encrypt.bat ^<файл^>
    echo.
    echo Пример: encrypt.bat mydocument.txt
    echo.
    exit /b 1
)

if not exist "%~1" (
    echo Ошибка: Файл "%~1" не найден!
    exit /b 1
)

echo.
echo Шифрование файла: %~1
echo.
set /p PASSWORD=Введите пароль: 

if "%PASSWORD%"=="" (
    echo Ошибка: Пароль не может быть пустым!
    exit /b 1
)

echo.
blowfish.exe -e -i "%~1" -o "%~1.enc" -k "%PASSWORD%"

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================
    echo Успешно! Зашифрованный файл: %~1.enc
    echo ========================================
    echo.
    echo ВАЖНО: Запомните пароль! Без него восстановить файл невозможно.
    echo.
) else (
    echo.
    echo Ошибка при шифровании!
)

pause

