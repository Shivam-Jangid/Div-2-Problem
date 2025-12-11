# GCD Tree

You are given a special tree construction problem. The tree has `n` nodes labeled from 1 to `n`, rooted at node 1. For each node `i` (from 2 to `n`), its parent must be a node with a smaller label (i.e., in the set {1, 2, ..., i-1}).

Each node `i` has a required value `g_i`, which must equal the GCD of all node values on the path from the root (node 1) to node `i`. The value of node 1 is fixed to `g_1`. For other nodes, you must assign values `v_i` in the range [1, `M`] such that the GCD condition holds.

Count the number of valid configurations, where a configuration consists of:
1. A valid tree structure (parent choices)
2. Valid value assignments `v_i` for all nodes

Output the answer modulo 10^9+7.

## Input
- First line: `n` and `M` (1 ≤ n ≤ 100, 1 ≤ M ≤ 10^9)
- Second line: `n` integers `g_1`, `g_2`, ..., `g_n` (1 ≤ g_i ≤ 10^9)

## Output
- A single integer: the number of valid configurations modulo 10^9+7

## Examples
**Input**:
3 4
2 1 1
**Output**:
12
**Explanation**:
- Node 1: v₁ = 2 (fixed)
- Node 2: parent=1, gcd(2, v₂)=1 → v₂ ∈ {1,3} (2 choices)
- Node 3:
  - Parent=1: gcd(2, v₃)=1 → v₃ ∈ {1,3} (2 choices)
  - Parent=2: gcd(1, v₃)=1 → v₃ ∈ {1,2,3,4} (4 choices)
- Total: 2 (for node 2) × (2 + 4) (for node 3) = 12

**Input**:
1 100
50
**Output**:
1
**Explanation**: Only one node with fixed value 50.

## Note
- If no valid configuration exists, output 0
- GCD of a single number is the number itself