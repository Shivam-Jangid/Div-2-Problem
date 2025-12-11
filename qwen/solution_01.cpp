#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

// Function to compute number of x in [1, X] such that gcd(x, K) == 1
long long count_coprime(long long K, long long X) {
    if (X <= 0) return 0;
    if (K == 1) return X % MOD;

    // Factor K into distinct primes
    long long temp = K;
    vector<long long> primes;
    for (long long d = 2; d * d <= temp; ++d) {
        if (temp % d == 0) {
            primes.push_back(d);
            while (temp % d == 0)
                temp /= d;
        }
    }
    if (temp > 1)
        primes.push_back(temp);

    // Remove duplicates (shouldn't be needed, but safe)
    sort(primes.begin(), primes.end());
    primes.erase(unique(primes.begin(), primes.end()), primes.end());

    int num_primes = primes.size();
    long long total = 0;

    // Inclusion-exclusion over all subsets of primes
    for (int mask = 0; mask < (1 << num_primes); ++mask) {
        long long prod = 1;
        int cnt_bits = 0;
        for (int i = 0; i < num_primes; ++i) {
            if (mask & (1 << i)) {
                prod *= primes[i];
                cnt_bits++;
            }
        }
        long long multiples = X / prod;
        if (cnt_bits % 2 == 0) {
            total += multiples;
        } else {
            total -= multiples;
        }
    }

    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    long long n, M;
    cin >> n >> M;

    vector<long long> g(n);
    for (int i = 0; i < n; ++i) {
        cin >> g[i];
    }

    // Check if root value is within [1, M]
    if (g[0] > M) {
        cout << 0 << endl;
        return 0;
    }

    // If only one node
    if (n == 1) {
        cout << 1 << endl;
        return 0;
    }

    long long ans = 1;

    // Process each node i from 2 to n (index 1 to n-1)
    for (int i = 1; i < n; ++i) {
        long long gi = g[i];
        long long X = M / gi;  // floor(M / gi)

        long long ways = 0;

        // Try all parents p: 0 to i-1
        for (int p = 0; p < i; ++p) {
            long long gp = g[p];

            // Check if gi divides gp
            if (gp % gi != 0) continue;

            long long K = gp / gi;
            long long c = count_coprime(K, X);
            ways = (ways + c) % MOD;
        }

        ans = (ans * ways) % MOD;

        // Early termination if no way
        if (ans == 0) break;
    }

    ans %= MOD;
    if (ans < 0) ans += MOD;

    cout << ans << endl;

    return 0;
}