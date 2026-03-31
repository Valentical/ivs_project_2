#!/bin/bash

# 1. Přeložení přímo v aktuální složce
g++ -O2 stddev.cpp -o stddev -lm

# 2. Funkční test (ten tvůj základ)
echo "--- Running functional test ---"
output=$(echo "1 2 3 4 5" | ./stddev)
expected="1.5811"

# Jednoduché porovnání přes 'bc' (hlídá přesnost na 3 desetinná místa)
check=$(echo "scale=4; abs=($output - $expected); if (abs < 0.001) 1 else 0" | bc -l 2>/dev/null)

if [ "$check" == "1" ]; then
    echo "Functional test: OK"
else
    echo "Functional test: FAIL (got $output, expected $expected)"
fi

# 3. Příprava dat pro profiling (10^6 čísel)
echo "--- Preparing data for profiling ---"
seq 1 1000000 | awk '{print rand()*100}' > data_1000000.txt

# 4. Spuštění profilingu
echo "--- Running profiling (this might take a while) ---"
# Spustíme Valgrind a výstup uložíme do souboru
valgrind --tool=callgrind --callgrind-out-file=profile_results.out ./stddev < data_1000000.txt

echo "------------------------------------------------"
echo "Profiling done. Analyze results with:"
echo "callgrind_annotate profile_results.out"