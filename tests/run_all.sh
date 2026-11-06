#!/bin/bash

set -e

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
TEST_DIR="$ROOT/tests/grade"

cd "$ROOT"

echo "=== Build library ==="
export HOSTTYPE=Testing
make re

echo
echo "=== Compile tests ==="

cc "$TEST_DIR/test0.c" -o "$TEST_DIR/test0"
cc "$TEST_DIR/test1.c" -o "$TEST_DIR/test1"
cc "$TEST_DIR/test2.c" -o "$TEST_DIR/test2"
cc "$TEST_DIR/test3.c" -I. -L. -lft_malloc -Wl,-rpath,. -o "$TEST_DIR/test3"
cc "$TEST_DIR/test4.c" -I. -L. -lft_malloc -Wl,-rpath,. -o "$TEST_DIR/test4"
cc "$TEST_DIR/test5.c" -I. -L. -lft_malloc -Wl,-rpath,. -o "$TEST_DIR/test5"

echo
echo "=== test0: baseline ==="
/usr/bin/time -v "$TEST_DIR/test0" 2>&1 | grep -E "Major|Minor|Maximum resident"

echo
echo "=== test1: malloc ==="
LD_PRELOAD="$ROOT/libft_malloc.so" \
/usr/bin/time -v "$TEST_DIR/test1" 2>&1 | grep -E "Major|Minor|Maximum resident"

echo
echo "=== test2: free/reuse ==="
LD_PRELOAD="$ROOT/libft_malloc.so" \
/usr/bin/time -v "$TEST_DIR/test2" 2>&1 | grep -E "Major|Minor|Maximum resident"

echo
echo "=== test3: realloc ==="
"$TEST_DIR/test3"

echo
echo "=== test4: show_alloc_mem ==="
"$TEST_DIR/test4"

echo
echo "=== test5: alignment ==="
"$TEST_DIR/test5"

echo
echo "=== DONE ==="