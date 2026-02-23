#!/bin/bash

set -e

BACKUP_BIN="./bin/backup"
TEST_SRC="tests/test_source_correctness"
TEST_DST="tests/test_dest_correctness"

echo "Setting up test environment..."
rm -rf "$TEST_SRC" "$TEST_DST"
mkdir -p "$TEST_SRC/dir1/dir2"
mkdir -p "$TEST_SRC/dir3"

echo "Test file 1" > "$TEST_SRC/file1.txt"
echo "Test file 2 in dir1" > "$TEST_SRC/dir1/file2.txt"
echo "Test file 3 in dir2" > "$TEST_SRC/dir1/dir2/file3.txt"
echo "Test file 4 in dir3" > "$TEST_SRC/dir3/file4.txt"

echo "This should be excluded" > "$TEST_SRC/temp.txt"
mkdir -p "$TEST_SRC/cache"
echo "Cache file" > "$TEST_SRC/cache/data.txt"

echo ""
echo "Test 1: Basic backup with exclusions"
echo "------------------------------------"
$BACKUP_BIN -s "$TEST_SRC" -d "$TEST_DST" -t 2 -o -e temp.txt -e cache

if [ ! -f "$TEST_DST/file1.txt" ]; then
    echo "FAILED: file1.txt not copied"
    exit 1
fi

if [ ! -f "$TEST_DST/dir1/file2.txt" ]; then
    echo "FAILED: dir1/file2.txt not copied"
    exit 1
fi

if [ ! -f "$TEST_DST/dir1/dir2/file3.txt" ]; then
    echo "FAILED: dir1/dir2/file3.txt not copied"
    exit 1
fi

if [ -f "$TEST_DST/temp.txt" ]; then
    echo "FAILED: temp.txt should be excluded"
    exit 1
fi

if [ -d "$TEST_DST/cache" ]; then
    echo "FAILED: cache directory should be excluded"
    exit 1
fi

echo "Test 1 PASSED: All files copied correctly, exclusions work"

echo ""
echo "Test 2: Content verification (checksums)"
echo "---------------------------------------"

SRC_HASH=$(md5sum "$TEST_SRC/file1.txt" | cut -d' ' -f1)
DST_HASH=$(md5sum "$TEST_DST/file1.txt" | cut -d' ' -f1)

if [ "$SRC_HASH" != "$DST_HASH" ]; then
    echo "FAILED: Checksum mismatch for file1.txt"
    exit 1
fi

echo "Test 2 PASSED: File contents match (checksums verified)"

echo ""
echo "Test 3: File count verification"
echo "------------------------------"

SRC_COUNT=$(find "$TEST_SRC" -type f ! -path "*/cache/*" ! -name "temp.txt" | wc -l)
DST_COUNT=$(find "$TEST_DST" -type f | wc -l)

if [ "$SRC_COUNT" != "$DST_COUNT" ]; then
    echo "FAILED: File count mismatch (src: $SRC_COUNT, dst: $DST_COUNT)"
    exit 1
fi

echo "Test 3 PASSED: Correct number of files copied ($SRC_COUNT files)"

echo ""
echo "ALL CORRECTNESS TESTS PASSED!"
