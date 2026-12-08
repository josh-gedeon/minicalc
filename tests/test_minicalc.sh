#!/usr/bin/env bash

set -e

passed=0
failed=0

check() {
    local expected="$1"
    shift

    local actual
    if actual=$(./minicalc "$@" 2>&1) &&
       [[ "$actual" == "$expected" ]]; then
        echo "PASS: $*"
        passed=$((passed + 1))
    else
        echo "FAIL: $*"
        echo "  Expected: $expected"
        echo "  Received: $actual"
        failed=$((failed + 1))
    fi
}

check_error() {
    if ./minicalc "$@" >/dev/null 2>&1; then
        echo "FAIL: $* (expected an error)"
        failed=$((failed + 1))
    else
        echo "PASS: $* (correctly rejected)"
        passed=$((passed + 1))
    fi
}

# Arithmetic
check "8" add 5 3
check "2" sub 5 3
check "15" mul 5 3
check "2.5" div 5 2
check "12" sqrt 144
check "1024" pow 2 10
check "1" mod 10 3

# GCD
check "6" gcd 12 18
check "12" gcd 48 36 24
check "5" gcd 0 5
check "1" gcd 7 13

# Anagrams
check "true" anagram listen silent
check "false" anagram hello world
check "true" anagram aabb bbaa
check "false" anagram abc abcd

# Invalid inputs
check_error div 10 0
check_error sqrt -4
check_error sqrt 144f
check_error gcd -5 10
check_error mod 10 0
check_error add abc 3
check_error add 5
check_error unknown
check_error pow 10 1000
check_error add nan 5

echo
echo "Passed: $passed"
echo "Failed: $failed"

if [[ "$failed" -ne 0 ]]; then
    exit 1
fi
