#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007;
const int MAX_PRIME = 35000;

vector<int> primes;
vector<bool> is_prime;

void precompute_primes() {
    is_prime.assign(MAX_PRIME+1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i <= MAX_PRIME; i++) {
        if (is_prime[i]) {
            primes.push_back(i);
            for (ll j = (ll)i*i; j <= MAX_PRIME; j += i) {
                is_prime[j] = false;
            }
        }
    }
}

vector<ll> factorize(ll x) {
    vector<ll> factors;
    ll temp = x;
    for (int p : primes) {
        if ((ll)p * p > temp) break;
        if (temp % p == 0) {
            factors.push_back(p);
            while (temp % p == 0) temp /= p;
        }
    }
    if (temp > 1) factors.push_back(temp);
    return factors;
}

ll count_coprime(ll X, ll A, unordered_map<ll, vector<ll>>& cache) {
    if (A == 1) return X;
    if (cache.find(A) == cache.end()) {
        cache[A] = factorize(A);
    }
    vector<ll>& pf = cache[A];
    int k = pf.size();
    ll res = 0;
    for (int mask = 0; mask < (1<<k); mask++) {
        ll prod = 1;
        int cnt = 0;
        for (int j = 0; j < k; j++) {
            if (mask & (1<<j)) {
                if (prod > X / pf[j]) {
                    prod = X + 1;
                    break;
                }
                prod *= pf[j];
                cnt++;
            }
        }
        if (prod > X) continue;
        ll term = X / prod;
        if (cnt % 2 == 0) res += term;
        else res -= term;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    precompute_primes();
    
    int n; ll M;
    cin >> n >> M;
    vector<ll> g(n+1);
    for (int i = 1; i <= n; i++) {
        cin >> g[i];
    }
    
    if (g[1] > M) {
        cout << 0 << '\n';
        return 0;
    }
    
    unordered_map<ll, vector<ll>> factor_cache;
    ll ans = 1;
    
    for (int i = 2; i <= n; i++) {
        ll total = 0;
        for (int p = 1; p < i; p++) {
            if (g[p] % g[i] != 0) continue;
            ll A = g[p] / g[i];
            ll X = M / g[i];
            if (X <= 0) continue;
            
            ll cnt = count_coprime(X, A, factor_cache);
            total = (total + cnt) % MOD;
        }
        ans = (ans * (total % MOD)) % MOD;
        if (ans < 0) ans += MOD;
    }
    
    cout << ans % MOD << '\n';
    return 0;
}