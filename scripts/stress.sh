#!/bin/bash
# Usage: scripts/stress.sh [number_of_tests]
# Compares bin/solution against bin/brute on random small inputs.
cd "$(dirname "$0")/.."
T=${1:-5000}
WS=(1 3 10 1000000000)
pass=0
for ((i = 1; i <= T; i++)); do
    mode=$((i % 7))
    n=$((2 + RANDOM % 8))
    if [ $mode -eq 1 ] || [ $mode -eq 3 ]; then
        m=$((n - 1 + RANDOM % 8))
    else
        m=$((RANDOM % (2 * n + 1)))
    fi
    wmax=${WS[$((RANDOM % 4))]}
    ./bin/generator $mode $i $n $m $wmax > /tmp/st_in.txt
    ./bin/validator < /tmp/st_in.txt || { echo "validator failed on test $i"; cp /tmp/st_in.txt fail_input.txt; exit 1; }
    ./bin/solution < /tmp/st_in.txt > /tmp/st_a.txt
    ./bin/brute < /tmp/st_in.txt > /tmp/st_b.txt
    if ! cmp -s /tmp/st_a.txt /tmp/st_b.txt; then
        echo "MISMATCH on test $i (saved to fail_input.txt)"
        cp /tmp/st_in.txt fail_input.txt
        exit 1
    fi
    pass=$((pass + 1))
done
echo "passed $pass / $T stress tests, 0 mismatches"
