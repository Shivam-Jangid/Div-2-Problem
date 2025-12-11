#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007;

ll gcd(ll a, ll b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

ll path_gcd(vector<ll>& values, vector<int>& parent, int node) {
    if (node == 1) return values[1];
    return gcd(path_gcd(values, parent, parent[node]), values[node]);
}

int main() {
    int n; ll M;
    cin >> n >> M;
    vector<ll> g(n+1);
    for (int i = 1; i <= n; i++) cin >> g[i];
    
    if (n > 5) {
        cout << "Brute-force only supports n<=5" << endl;
        return 0;
    }
    
    if (g[1] > M) {
        cout << 0 << endl;
        return 0;
    }
    
    vector<int> parent(n+1, 0);
    vector<ll> values(n+1);
    values[1] = g[1];
    
    ll ans = 0;
    function<void(int)> dfs = [&](int i) {
        if (i > n) {
            bool valid = true;
            for (int j = 1; j <= n; j++) {
                if (path_gcd(values, parent, j) != g[j]) {
                    valid = false;
                    break;
                }
            }
            if (valid) ans = (ans + 1) % MOD;
            return;
        }
        
        for (int p = 1; p < i; p++) {
            parent[i] = p;
            for (ll v = 1; v <= M; v++) {
                values[i] = v;
                dfs(i+1);
            }
        }
    };
    
    dfs(2);
    cout << ans % MOD << endl;
    return 0;
}