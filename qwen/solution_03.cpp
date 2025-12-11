#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

const long long MOD = 1000000007;

long long gcd(long long a, long long b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

bool isDiv(long long a, long long b) {
    return a % b == 0;
}

vector<long long> getPrimeFactors(long long n) {
    vector<long long> factors;
    if (n <= 1) return factors;
    
    // Factor out 2
    if (n % 2 == 0) {
        factors.push_back(2);
        while (n % 2 == 0) {
            n /= 2;
        }
    }
    
    // Factor out odd numbers
    for (long long i = 3; i * i <= n; i += 2) {
        if (n % i == 0) {
            factors.push_back(i);
            while (n % i == 0) {
                n /= i;
            }
        }
    }
    
    // If n is still > 1, then it's prime
    if (n > 1) {
        factors.push_back(n);
    }
    
    return factors;
}

long long countCoprime(long long A, long long B) {
    if (B <= 0) return 0;
    if (A == 1) return B;
    
    vector<long long> primes = getPrimeFactors(A);
    int n = primes.size();
    long long count = 0;
    
    // Inclusion-exclusion over all subsets of prime factors
    for (int mask = 0; mask < (1 << n); mask++) {
        long long product = 1;
        int bits = 0;
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                product *= primes[i];
                bits++;
                // Avoid overflow in product
                if (product > B) break;
            }
        }
        if (product > B) {
            if (bits % 2 == 0) {
                count += 0;
            } else {
                count -= 0;
            }
        } else {
            long long term = B / product;
            if (bits % 2 == 0) {
                count += term;
            } else {
                count -= term;
            }
        }
    }
    
    return count;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    long long n, M;
    cin >> n >> M;
    
    vector<long long> g(n);
    for (int i = 0; i < n; i++) {
        cin >> g[i];
    }
    
    // Check if g[0] <= M (v1 = g1 must be <= M)
    if (g[0] > M) {
        cout << 0 << endl;
        return 0;
    }
    
    // Check if all g[i] divide g[0]
    for (int i = 1; i < n; i++) {
        if (!isDiv(g[0], g[i])) {
            cout << 0 << endl;
            return 0;
        }
    }
    
    long long total = 1;
    
    // Process nodes 2 to n (index 1 to n-1)
    for (int i = 1; i < n; i++) {
        long long ways = 0;
        long long B = M / g[i]; // floor(M / g[i])
        
        // Try all possible parents j < i
        for (int j = 0; j < i; j++) {
            // Check if g[i] divides g[j]
            if (isDiv(g[j], g[i])) {
                long long A = g[j] / g[i];
                long long count = countCoprime(A, B);
                ways = (ways + count) % MOD;
            }
        }
        
        if (ways == 0) {
            cout << 0 << endl;
            return 0;
        }
        
        total = (total * ways) % MOD;
    }
    
    cout << total << endl;
    return 0;
}