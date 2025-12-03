#!/bin/bash

echo "╔══════════════════════════════════════════════════╗"
echo "║      SOCIAL NETWORK ANALYSIS - TEST SUITE        ║"
echo "╚══════════════════════════════════════════════════╝"
echo ""

# Colors
GREEN='\033[0;32m'
RED='\033[0;31m'
NC='\033[0m' # No Color

# Test counter
TESTS_PASSED=0
TESTS_FAILED=0

# Function to run a test
run_test() {
    local test_name="$1"
    shift
    local command="$@"
    
    echo -n "Testing: $test_name... "
    
    if $command > /dev/null 2>&1; then
        echo -e "${GREEN}✓ PASS${NC}"
        ((TESTS_PASSED++))
    else
        echo -e "${RED}✗ FAIL${NC}"
        ((TESTS_FAILED++))
    fi
}

# Compile
echo "[1/12] Compiling project..."
make clean > /dev/null 2>&1
if make > /dev/null 2>&1; then
    echo -e "${GREEN}✓ Compilation successful${NC}"
else
    echo -e "${RED}✗ Compilation failed${NC}"
    exit 1
fi
echo ""

# Create test directories
mkdir -p results/graphs results/tables
mkdir -p datasets

# Create tiny test dataset if it doesn't exist
if [ ! -f datasets/tiny.txt ]; then
    echo "0 1
0 2
1 2
2 3
3 4" > datasets/tiny.txt
fi

# Run tests
echo "Running tests..."
echo ""

run_test "Load tiny dataset" ./social_network load datasets/tiny.txt
run_test "Generate random graph" ./social_network random 50 0.1
run_test "Generate scale-free graph" ./social_network scalefree 50 3
run_test "Save graph" ./social_network save results/test_output.txt
run_test "Load saved graph" ./social_network load results/test_output.txt
run_test "BFS components" ./social_network bfs
run_test "DFS components" ./social_network dfs
run_test "DSU components" ./social_network dsu
run_test "Compare algorithms" ./social_network compare
run_test "Export to Graphviz" ./social_network export results/graphs/test.dot

# Test with real datasets if available
if [ -f datasets/karate.txt ]; then
    run_test "Load Karate Club" ./social_network load datasets/karate.txt
    run_test "Karate Club components" ./social_network bfs
fi

# Summary
echo ""
echo "╔══════════════════════════════════════════════════╗"
echo "║                  TEST SUMMARY                    ║"
echo "╚══════════════════════════════════════════════════╝"
echo -e "Tests Passed: ${GREEN}$TESTS_PASSED${NC}"
echo -e "Tests Failed: ${RED}$TESTS_FAILED${NC}"

if [ $TESTS_FAILED -eq 0 ]; then
    echo -e "\n${GREEN}✓ ALL TESTS PASSED!${NC}"
    exit 0
else
    echo -e "\n${RED}✗ SOME TESTS FAILED${NC}"
    exit 1
fi