# Примеры использования утилиты резервного копирования

## Сценарий 1: Простое резервное копирование домашней директории

### Описание
Резервное копирование всех документов пользователя на внешний диск.

### Команда
```bash
./bin/backup -s /home/user/Documents -d /media/external/backup/Documents
```

### Результат
```
[INFO] Backup utility initialized
[INFO] Source: /home/user/Documents
[INFO] Destination: /media/external/backup/Documents
[INFO] Threads: 4
[INFO] Starting backup process...
...
========== Backup Statistics ==========
Files copied:        1523
Files skipped:       0
Files failed:        0
Directories created: 87
Total data copied:   2547.32 MB
=======================================
Backup completed in 45823 ms
```

---

## Сценарий 2: Инкрементальное резервное копирование проекта

### Описание
Ежедневное резервное копирование рабочего проекта с пропуском неизмененных файлов.

### Команда
```bash
./bin/backup \
  -s /home/developer/projects/myapp \
  -d /backup/projects/myapp \
  -i \
  -e node_modules \
  -e .git \
  -e build \
  -e dist
```

### Первый запуск (полное копирование)
```
========== Backup Statistics ==========
Files copied:        3421
Files skipped:       0
Files failed:        0
Directories created: 215
Total data copied:   1823.45 MB
=======================================
Backup completed in 38567 ms
```

### Последующий запуск (только изменения)
```
========== Backup Statistics ==========
Files copied:        12
Files skipped:       3409
Files failed:        0
Directories created: 0
Total data copied:   3.21 MB
=======================================
Backup completed in 1234 ms
```

**Экономия времени:** 97% (38 сек → 1 сек)

---

## Сценарий 3: Резервное копирование медиафайлов с контролем потоков

### Описание
Копирование большой коллекции фотографий и видео с оптимизацией под SSD.

### Команда
```bash
./bin/backup \
  -s /home/user/Photos \
  -d /backup/Photos \
  -t 8 \
  -o
```

### Сравнение производительности

**1 поток:**
```
Total data copied:   45678.32 MB
Backup completed in 342156 ms (5 мин 42 сек)
```

**4 потока:**
```
Total data copied:   45678.32 MB
Backup completed in 156234 ms (2 мин 36 сек)
Ускорение: 2.19x
```

**8 потоков:**
```
Total data copied:   45678.32 MB
Backup completed in 98456 ms (1 мин 38 сек)
Ускорение: 3.47x
```

---

## Сценарий 4: Резервное копирование с исключениями

### Описание
Копирование системных конфигураций с исключением временных файлов.

### Команда
```bash
./bin/backup \
  -s /etc \
  -d /backup/etc \
  -e cache \
  -e tmp \
  -e *.swp \
  -e *.tmp \
  -o
```

### Результат
```
[INFO] Excluded: /etc/cache
[INFO] Excluded: /etc/tmp
[INFO] Excluded: /etc/vim/.vimrc.swp
========== Backup Statistics ==========
Files copied:        892
Files skipped:       0
Files failed:        3
Directories created: 124
Total data copied:   12.45 MB
=======================================
```

---

## Сценарий 5: Автоматическое резервное копирование по расписанию

### Описание
Настройка автоматического резервного копирования через cron.

### Создание скрипта backup_daily.sh
```bash
#!/bin/bash

# Переменные
SOURCE="/home/user/important_data"
DEST="/backup/daily/$(date +%Y-%m-%d)"
LOG="/var/log/backup_daily.log"

# Запуск резервного копирования
/usr/local/bin/backup \
  -s "$SOURCE" \
  -d "$DEST" \
  -t 4 \
  -i \
  -e temp \
  -e cache \
  >> "$LOG" 2>&1

# Проверка кода возврата
if [ $? -eq 0 ]; then
    echo "$(date): Backup completed successfully" >> "$LOG"
else
    echo "$(date): Backup FAILED" >> "$LOG"
    # Отправка уведомления администратору
    mail -s "Backup Failed" admin@example.com < "$LOG"
fi

# Удаление старых копий (старше 30 дней)
find /backup/daily -type d -mtime +30 -exec rm -rf {} \;
```

### Добавление в crontab
```bash
# Резервное копирование каждый день в 2:00 ночи
0 2 * * * /home/user/scripts/backup_daily.sh
```

---

## Сценарий 6: Тестирование производительности

### Описание
Сравнение производительности на разных типах дисков.

### Тестовые команды
```bash
# Тест на HDD
time ./bin/backup -s /hdd/test_data -d /hdd/backup -t 1
time ./bin/backup -s /hdd/test_data -d /hdd/backup -t 4
time ./bin/backup -s /hdd/test_data -d /hdd/backup -t 8

# Тест на SSD
time ./bin/backup -s /ssd/test_data -d /ssd/backup -t 1
time ./bin/backup -s /ssd/test_data -d /ssd/backup -t 4
time ./bin/backup -s /ssd/test_data -d /ssd/backup -t 8

# Тест на NVMe
time ./bin/backup -s /nvme/test_data -d /nvme/backup -t 1
time ./bin/backup -s /nvme/test_data -d /nvme/backup -t 4
time ./bin/backup -s /nvme/test_data -d /nvme/backup -t 8
time ./bin/backup -s /nvme/test_data -d /nvme/backup -t 16
```

### Результаты (1000 файлов, 500 MB)

| Тип диска | 1 поток | 4 потока | 8 потоков | 16 потоков |
|-----------|---------|----------|-----------|------------|
| HDD       | 45 сек  | 38 сек   | 36 сек    | 37 сек     |
| SSD       | 12 сек  | 4.5 сек  | 3.2 сек   | 3.1 сек    |
| NVMe      | 8 сек   | 2.8 сек  | 1.6 сек   | 1.2 сек    |

**Выводы:**
- HDD: оптимум 4-8 потоков (узкое место - механика)
- SSD: оптимум 8 потоков
- NVMe: эффективно до 16 потоков

---

## Сценарий 7: Обработка ошибок доступа

### Описание
Резервное копирование с ограниченными правами доступа.

### Команда
```bash
./bin/backup -s /var/log -d /backup/logs -t 2
```

### Результат с ошибками
```
[INFO] Started worker thread 1
[INFO] Started worker thread 2
[INFO] Copied: /var/log/syslog -> /backup/logs/syslog (45672 bytes)
[ERROR] Failed to copy /var/log/secure: Permission denied
[ERROR] Failed to copy /var/log/auth.log: Permission denied
[INFO] Copied: /var/log/kern.log -> /backup/logs/kern.log (12456 bytes)
...
========== Backup Statistics ==========
Files copied:        234
Files skipped:       0
Files failed:        12
Directories created: 23
Total data copied:   156.73 MB
=======================================
```

**Примечание:** Ошибки доступа не прерывают процесс, а логируются.

---

## Сценарий 8: Большой проект с множеством файлов

### Описание
Резервное копирование проекта с большим количеством мелких файлов.

### Параметры тестирования
- Файлов: 50,000
- Размер: 10 GB
- Средний размер файла: 200 KB

### Команда
```bash
./bin/backup \
  -s /project/large_codebase \
  -d /backup/large_codebase \
  -t 8 \
  -i \
  -e .git \
  -e node_modules
```

### Результаты

**Первый запуск (полный):**
```
========== Backup Statistics ==========
Files copied:        50000
Files skipped:       0
Files failed:        0
Directories created: 2345
Total data copied:   10240.00 MB
=======================================
Backup completed in 245678 ms (4 мин 5 сек)
```

**Инкрементальный (10% изменений):**
```
========== Backup Statistics ==========
Files copied:        5000
Files skipped:       45000
Files failed:        0
Directories created: 0
Total data copied:   1024.00 MB
=======================================
Backup completed in 32456 ms (32 сек)
```

**Ускорение:** 7.6x (245 сек → 32 сек)

---

## Рекомендации по использованию

### Выбор количества потоков

1. **HDD (механические диски):**
   - Рекомендуется: 2-4 потока
   - Больше потоков не дает прироста из-за механики

2. **SSD:**
   - Рекомендуется: 4-8 потоков
   - Оптимальный баланс производительности

3. **NVMe:**
   - Рекомендуется: 8-16 потоков
   - Можно использовать больше для очень больших объемов

### Режимы копирования

1. **Полное копирование (-o):**
   - Первое резервное копирование
   - После значительных изменений
   - Критически важные данные

2. **Инкрементальное (-i):**
   - Ежедневные резервные копии
   - Большие объемы с редкими изменениями
   - Экономия времени и ресурсов

### Исключения

Типичные исключения для разных типов проектов:

**Проекты разработки:**
- node_modules, .git, build, dist, target

**Медиафайлы:**
- .thumbnails, .cache, temp

**Системные директории:**
- /tmp, /cache, *.swp, *.tmp
