#!/bin/bash

# Скрипт создания тестовых данных для проверки производительности

TEST_DIR="tests/test_source"
rm -rf "$TEST_DIR"
mkdir -p "$TEST_DIR"

echo "Creating test directory structure..."

# Создаём структуру каталогов
for i in {1..10}; do
    mkdir -p "$TEST_DIR/dir_$i/subdir_a"
    mkdir -p "$TEST_DIR/dir_$i/subdir_b"
    mkdir -p "$TEST_DIR/dir_$i/subdir_c"
done

echo "Generating test files..."

# Создаём файлы разных размеров
file_count=0

# Маленькие файлы (1-10 KB) - 600 файлов
for i in {1..10}; do
    for j in {1..60}; do
        size=$((RANDOM % 10 + 1))
        dd if=/dev/urandom of="$TEST_DIR/dir_$i/subdir_a/small_file_$j.dat" bs=1K count=$size 2>/dev/null
        ((file_count++))
    done
done

# Средние файлы (50-100 KB) - 300 файлов
for i in {1..10}; do
    for j in {1..30}; do
        size=$((RANDOM % 50 + 50))
        dd if=/dev/urandom of="$TEST_DIR/dir_$i/subdir_b/medium_file_$j.dat" bs=1K count=$size 2>/dev/null
        ((file_count++))
    done
done

# Большие файлы (200-500 KB) - 100 файлов
for i in {1..10}; do
    for j in {1..10}; do
        size=$((RANDOM % 300 + 200))
        dd if=/dev/urandom of="$TEST_DIR/dir_$i/subdir_c/large_file_$j.dat" bs=1K count=$size 2>/dev/null
        ((file_count++))
    done
done

# Текстовые файлы для тестирования
for i in {1..10}; do
    echo "This is test file $i" > "$TEST_DIR/dir_$i/readme_$i.txt"
    ((file_count++))
done

total_size=$(du -sh "$TEST_DIR" | cut -f1)
echo "Test data created: $file_count files, total size: $total_size"
