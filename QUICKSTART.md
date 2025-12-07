# 🚀 Быстрый старт - Blowfish CLI

## За 5 минут до первого шифрования

### Шаг 1: Компиляция

```cmd
gcc -Wall -O2 -o blowfish.exe Main.c Blowfish.c
```

### Шаг 2: Проверка

```cmd
blowfish.exe -t
```

Должно появиться:
```
✓ Self-test PASSED
  Algorithm is working correctly!
```

### Шаг 3: Ваше первое шифрование

Создайте тестовый файл:
```cmd
echo Hello, World! > test.txt
```

Зашифруйте:
```cmd
blowfish.exe -e -i test.txt -o test.enc -k MyPassword
```

Дешифруйте:
```cmd
blowfish.exe -d -i test.enc -o restored.txt -k MyPassword
```

Проверьте результат:
```cmd
type restored.txt
```

**Готово!** Теперь вы можете шифровать любые файлы!

---

## 📝 Шпаргалка команд

| Задача | Команда |
|--------|---------|
| **Зашифровать** | `blowfish.exe -e -i file.txt -o file.enc -k password` |
| **Расшифровать** | `blowfish.exe -d -i file.enc -o file.txt -k password` |
| **Тест** | `blowfish.exe -t` |
| **Справка** | `blowfish.exe -h` |

---

## 🎯 Типичные сценарии

### Защитить личный документ

```cmd
blowfish.exe -e -i diary.txt -o diary.enc -k MySecretPassword
del diary.txt
```

### Зашифровать все фото в папке

```powershell
Get-ChildItem *.jpg | ForEach-Object {
    blowfish.exe -e -i $_.Name -o "$($_.Name).enc" -k PhotoPassword
}
```

### Создать зашифрованный бэкап

```cmd
REM Создаем архив
tar -a -c -f backup.zip Documents\*

REM Шифруем
blowfish.exe -e -i backup.zip -o backup.zip.enc -k BackupPassword2024

REM Удаляем незашифрованный
del backup.zip
```

---

## ⚡ Еще быстрее - используйте batch-скрипты

### Просто перетащите файл на `encrypt.bat`

Или из командной строки:
```cmd
encrypt.bat mydocument.txt
```

Скрипт попросит ввести пароль и автоматически создаст `.enc` файл.

### Для дешифрования - `decrypt.bat`

```cmd
decrypt.bat mydocument.txt.enc
```

---

## ❓ Частые вопросы

**Q: Какой длины должен быть пароль?**  
A: Минимум 8 символов, рекомендуется 12-16 с цифрами и символами.

**Q: Можно ли восстановить файл без пароля?**  
A: Нет! Храните пароли в безопасном месте.

**Q: Какие файлы можно шифровать?**  
A: Любые! Текст, изображения, видео, архивы, базы данных - всё что угодно.

**Q: Насколько безопасен Blowfish?**  
A: Blowfish - проверенный временем алгоритм, использовался во многих программах. Для новых проектов часто рекомендуют AES, но Blowfish остается надежным выбором.

**Q: Можно ли расшифровать файл на другом компьютере?**  
A: Да! Просто скопируйте `blowfish.exe` и зашифрованный файл. Главное - помните пароль.

---

## 🎓 Следующие шаги

- Прочитайте `README.md` для подробной информации
- Изучите `EXAMPLES.md` для продвинутых сценариев
- Создайте свой workflow для регулярного шифрования важных данных

---

**Приятного использования! 🔐**

