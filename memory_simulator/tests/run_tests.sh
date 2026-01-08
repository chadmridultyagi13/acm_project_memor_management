nano tests/run_tests.sh
#!/bin/bash

echo "=============================="
echo " Running Memory Simulator Tests"
echo "=============================="

echo
echo ">>> Basic Allocation Test"
./memsim < tests/basic_allocation.txt

echo
echo ">>> Strategy Comparison Test"
./memsim < tests/strategy_comparison.txt

echo
echo ">>> Fragmentation Test"
./memsim < tests/fragmentation_test.txt

echo
echo ">>> Buddy Allocator Test"
./memsim < tests/buddy_test.txt

echo
echo ">>> Cache Access Test"
./memsim < tests/cache_test.txt

echo
echo ">>> Cache Dump Test"
./memsim < tests/cache_dump_test.txt

echo
echo "=============================="
echo " All tests completed"
echo "=============================="
