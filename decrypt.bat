@echo off
REM Batch script для быстрого дешифрования файлов
REM Использование: decrypt.bat <зашифрованный_файл>

if "%~1"=="" (
    echo.
    echo =====================================
    echo Blowfish - Быстрое дешифрование файла
    echo =====================================
    echo.
    echo Использование: decrypt.bat ^<зашифрованный_файл^>
    echo.
    echo Пример: decrypt.bat mydocument.txt.enc
    echo.
    exit /b 1
)

if not exist "%~1" (
    echo Ошибка: Файл "%~1" не найден!
    exit /b 1
)

echo.
echo Дешифрование файла: %~1
echo.
set /p PASSWORD=Введите пароль: 

if "%PASSWORD%"=="" (
    echo Ошибка: Пароль не может быть пустым!
    exit /b 1
)

REM Определяем имя выходного файла (убираем .enc если есть)
set OUTFILE=%~1
if /I "%~x1"==".enc" (
    set OUTFILE=%~n1
) else (
    set OUTFILE=%~1.dec
)

echo.
blowfish.exe -d -i "%~1" -o "%OUTFILE%" -k "%PASSWORD%"

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================
    echo Успешно! Дешифрованный файл: %OUTFILE%
    echo ========================================
    echo.
) else (
    echo.
    echo Ошибка при дешифровании!
    echo Возможно, указан неправильный пароль?
)

pause

