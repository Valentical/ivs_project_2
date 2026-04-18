#!/bin/bash

cd "$(dirname "$0")/../profiling" || exit

echo "--- Compiling ---"
g++ -O2 profiling.cpp ../src/matlib.cpp -I../src -o stddev

echo "--- Running functional test ---"
output=$(echo "1 2 3 4 5" | ./stddev)
expected="1.5811"

check=$(echo "if (($output - $expected) < 0.01 && ($output - $expected) > -0.01) 1 else 0" | bc -l 2>/dev/null)

if [ "$check" == "1" ]; then
    echo "Functional test: OK"
else
    echo "Functional test: FAIL (got $output, expected $expected)"
fi

echo "--- Preparing data for profiling ---"
python3 -c "import random; print(*(random.uniform(0, 100) for _ in range(1000000)))" > data_1000000.txt

echo "--- Running profiling ---"
valgrind --tool=callgrind --callgrind-out-file=profile_results.out ./stddev < data_1000000.txt
