# Быстрый старт

## Системные требования

- **ОС:** Linux (Ubuntu 18.04+, Debian 10+, Fedora 30+, или аналоги)
- **Компилятор:** g++ 7.0+ с поддержкой C++17
- **Утилиты:** make, bash
- **Память:** минимум 100 MB
- **Диск:** зависит от объема копируемых данных

## Установка и сборка

### 1. Распаковка проекта

```bash
cd /path/to/project
unzip backup_utility.zip
cd backup_utility
```

### 2. Сборка с помощью Make

```bash
make
```

Или для очистки и пересборки:

```bash
make clean
make
```

### 3. Альтернативная сборка с помощью CMake

```bash
mkdir build
cd build
cmake ..
make
```

## Быстрый тест

### Простой тест
```bash
# Создать тестовые данные
mkdir -p test_src test_dst
echo "Test file" > test_src/test.txt

# Запустить копирование
./bin/backup -s test_src -d test_dst

# Проверить результат
cat test_dst/test.txt
```

### Автоматические тесты
```bash
# Тест корректности (быстро, ~3 сек)
make test-correctness

# Тест инкрементального режима (~5 сек)
make test-incremental

# Тест производительности (~30 сек)
make test-performance

# Все тесты сразу
make test
```

## Основные команды

### Базовое использование
```bash
./bin/backup -s <источник> -d <назначение>
```

### С дополнительными опциями
```bash
# 4 потока, инкрементальный режим
./bin/backup -s /data -d /backup -t 4 -i

# С исключениями
./bin/backup -s /project -d /backup -e node_modules -e .git

# Принудительная перезапись
./bin/backup -s /src -d /dst -o
```

### Справка
```bash
./bin/backup --help
```

## Интерпретация результатов

### Статистика выполнения
```
========== Backup Statistics ==========
Files copied:        1523      ← Скопировано файлов
Files skipped:       847       ← Пропущено (инкрементально)
Files failed:        2         ← Ошибки копирования
Directories created: 45        ← Создано директорий
Total data copied:   156.73 MB ← Объем данных
=======================================
```

### Лог-файл
Подробный лог операций сохраняется в `backup.log`:
```bash
tail -f backup.log  # Просмотр в реальном времени
grep ERROR backup.log  # Поиск ошибок
```

## Типичные проблемы и решения

### Ошибка: "Source path does not exist"
**Проблема:** Исходная директория не найдена
**Решение:** Проверьте правильность пути
```bash
ls -la /path/to/source
./bin/backup -s /correct/path -d /dest
```

### Ошибка: "Permission denied"
**Проблема:** Недостаточно прав доступа
**Решение:** Запустите с правами root или измените права
```bash
sudo ./bin/backup -s /var/log -d /backup/logs
```

### Низкая производительность
**Проблема:** Копирование идет медленно
**Решение:** Увеличьте количество потоков
```bash
# Для SSD/NVMe
./bin/backup -s /src -d /dst -t 8

# Для проверки оптимального числа
./bin/backup -s /src -d /dst -t 4
./bin/backup -s /src -d /dst -t 8
```

## Рекомендации по использованию

### Для ежедневного резервного копирования
```bash
./bin/backup -s /important/data -d /backup/data -i -t 4
```
Инкрементальный режим (`-i`) ускорит повторные запуски.

### Для первого резервного копирования
```bash
./bin/backup -s /large/dataset -d /backup/dataset -o -t 8
```
Режим перезаписи (`-o`) и больше потоков (`-t 8`).

### Для систем с ограниченными ресурсами
```bash
./bin/backup -s /data -d /backup -t 2
```
Меньше потоков снижает нагрузку на систему.

## Автоматизация

### Добавление в cron для ежедневного выполнения
```bash
# Редактировать crontab
crontab -e

# Добавить строку (выполнение в 2:00 каждую ночь)
0 2 * * * /usr/local/bin/backup -s /data -d /backup -i -t 4 >> /var/log/backup.log 2>&1
```

### Скрипт для автоматизации
```bash
#!/bin/bash
DATE=$(date +%Y-%m-%d)
/usr/local/bin/backup -s /home -d /backup/$DATE -i -t 4
```

## Поддержка

- **Документация:** См. `README.md` и файлы в `docs/`
- **Логи:** `backup.log` в текущей директории
- **Тесты:** `make test` для проверки работоспособности
