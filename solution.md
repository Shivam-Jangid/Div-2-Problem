## Key Insight
The GCD condition for node `i` depends only on:
1. Its parent `p`'s path GCD `g_p`
2. Its own value `v_i`

Specifically:  
`gcd(g_p, v_i) = g_i`  
This requires:
- `g_i` divides `g_p`
- `v_i` must be a multiple of `g_i`
- Let `A = g_p / g_i` and `t = v_i / g_i`, then `gcd(A, t) = 1`

## Algorithm
1. **Initialization**:
   - If `g_1 > M`, output 0 (node 1's value is fixed)
   - Precompute primes up to √(10^9) ≈ 35000 using sieve

2. **Dynamic Programming**:
   - `ans = 1` (base case for node 1)
   - For each node `i` from 2 to `n`:
     - `total = 0`
     - For each possible parent `p` (1 to i-1):
       - Skip if `g_i` doesn't divide `g_p`
       - Compute `A = g_p / g_i` and `X = floor(M / g_i)`
       - If `X = 0`, skip
       - Count numbers `t ∈ [1, X]` with `gcd(t, A) = 1` using inclusion-exclusion:
         - Factorize `A` (cache results)
         - For each subset of distinct prime factors of `A`:
           - Compute product `d` of primes in subset
           - Add/subtract `floor(X / d)` based on subset parity
       - Add count to `total`
     - Multiply `ans` by `total` (mod 10^9+7)

3. **Output** `ans`

## Complexity
- **Precomputation**: Sieve up to 35000 (O(n log log n))
- **Main Loop**: O(n²) iterations
- **Factorization**: O(π(√A)) per distinct `A` (≈3400 operations)
- **Inclusion-Exclusion**: O(2^ω) per query (ω = distinct primes, ≤10)
- **Total**: O(n² · (3400 + 1024)) ≈ 5e6 operations for n=100

## Correctness
- The recurrence correctly accumulates valid configurations:
  - Tree structures are counted implicitly through parent choices
  - Value assignments satisfy GCD constraints via inclusion-exclusion
  - Modular arithmetic prevents overflow
- Edge cases handled:
  - `g_1 > M` → 0
  - No valid parents for some node → 0
  - `g_i = 1` (all values coprime to 1)

## Optimizations
- Prime sieve precomputation
- Factorization caching for repeated `A` values
- Early termination when `d > X` in inclusion-exclusion