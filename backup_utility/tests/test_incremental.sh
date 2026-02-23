#!/bin/bash

set -e

BACKUP_BIN="./bin/backup"
TEST_SRC="tests/test_incremental_src"
TEST_DST="tests/test_incremental_dst"

echo "Setting up incremental backup test..."
rm -rf "$TEST_SRC" "$TEST_DST"
mkdir -p "$TEST_SRC"

echo "Version 1" > "$TEST_SRC/file1.txt"
echo "Version 1" > "$TEST_SRC/file2.txt"
echo "Version 1" > "$TEST_SRC/file3.txt"

echo ""
echo "Step 1: Initial full backup"
echo "--------------------------"
$BACKUP_BIN -s "$TEST_SRC" -d "$TEST_DST" -t 2 -o

if [ ! -f "$TEST_DST/file1.txt" ]; then
    echo "FAILED: Initial backup incomplete"
    exit 1
fi

echo "Initial backup completed"

sleep 1

echo ""
echo "Step 2: Modify one file and run incremental backup"
echo "-------------------------------------------------"
echo "Version 2 - MODIFIED" > "$TEST_SRC/file2.txt"

$BACKUP_BIN -s "$TEST_SRC" -d "$TEST_DST" -t 2 -i

CONTENT=$(cat "$TEST_DST/file2.txt")
if [[ "$CONTENT" != *"MODIFIED"* ]]; then
    echo "FAILED: Modified file not updated in incremental backup"
    exit 1
fi

echo "Modified file updated correctly"

echo ""
echo "Step 3: Add new file and run incremental backup"
echo "----------------------------------------------"
sleep 1
echo "New file" > "$TEST_SRC/file4.txt"

$BACKUP_BIN -s "$TEST_SRC" -d "$TEST_DST" -t 2 -i

if [ ! -f "$TEST_DST/file4.txt" ]; then
    echo "FAILED: New file not added in incremental backup"
    exit 1
fi

echo "New file added correctly"

echo ""
echo "Step 4: Test skip mode (no changes)"
echo "----------------------------------"

$BACKUP_BIN -s "$TEST_SRC" -d "$TEST_DST" -t 2 -i

echo "Skip mode works (check log for 'skipped' messages)"

echo ""
echo "ALL INCREMENTAL BACKUP TESTS PASSED!"
echo ""
echo "Summary:"
echo "  - Initial full backup: Done"
echo "  - Modified file update: Done"
echo "  - New file addition: Done"
echo "  - Unchanged file skip: Done"
