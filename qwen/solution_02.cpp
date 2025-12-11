#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

vector<long long> get_primes(long long n) {
    vector<long long> primes;
    long long temp = n;
    for (long long i = 2; i * i <= temp; ++i) {
        if (n % i == 0) {
            primes.push_back(i);
            while (n % i == 0) n /= i;
        }
    }
    if (n > 1) primes.push_back(n);
    return primes;
}

long long count_coprime(long long X, long long N) {
    if (N == 0) return 0;
    if (X == 1) return N;

    vector<long long> primes = get_primes(X);
    int k = primes.size();
    long long cnt = 0;

    for (int mask = 0; mask < (1 << k); ++mask) {
        long long prod = 1;
        int sign = 1;
        for (int i = 0; i < k; ++i) {
            if (mask & (1 << i)) {
                prod *= primes[i];
                sign *= -1;
            }
        }
        cnt += sign * (N / prod);
    }
    return cnt;
}

long long count_valid_values(long long A, long long B, long long M) {
    if (M < B) return 0;
    if (A % B != 0) return 0;
    long long Ap = A / B;
    long long max_y = M / B;
    return count_coprime(Ap, max_y);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long M_val;
    cin >> n >> M_val;

    vector<long long> g(n+1);
    for (int i = 1; i <= n; ++i) {
        cin >> g[i];
    }

    if (g[1] > M_val) {
        cout << 0 << endl;
        return 0;
    }

    long long ans = 1;

    for (int i = 2; i <= n; ++i) {
        long long total_ways = 0;
        for (int p = 1; p < i; ++p) {
            if (g[p] % g[i] != 0) continue;
            long long ways = count_valid_values(g[p], g[i], M_val);
            total_ways = (total_ways + ways) % MOD;
        }
        ans = (ans * total_ways) % MOD;
    }

    cout << ans << endl;
    return 0;
}