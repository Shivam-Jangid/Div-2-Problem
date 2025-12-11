# GCD Tree Problem Package

## Overview
This package contains a complete competitive programming problem "GCD Tree" designed for Codeforces Div1/Div2. The problem involves counting valid tree structures and value assignments satisfying path GCD constraints.

## Files
- `idea.md`: Development history and design rationale
- `problem.md`: Complete problem statement
- `solution.md`: Algorithm explanation and complexity analysis
- `solution.cpp`: Optimal solution (accepted)
- `qwen/`: Three failing solutions from Qwen model attempts
- `test_cases/`: 5 hand-crafted test cases with edge conditions
- `requirements.json`: Time (2s) and memory (256MB) limits
- `solution_bf.cpp`: Brute-force solution for small n (n≤5)

## Validation
- Original problem with no search-engine matches
- Solutions verified against provided test cases
- Qwen solutions fail on at least one test case each
- Optimal solution handles constraints efficiently

## Usage
1. Compile `solution.cpp` with C++17
2. Run against test cases in `test_cases/` directory
3. Verify outputs match `.out` files

Note: Brute-force solution only works for n≤5 due to exponential complexity.