#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// Simple random number generator
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
int randint(int l, int r) {
    uniform_int_distribution<int> dist(l, r);
    return dist(rng);
}

ll randll(ll l, ll r) {
    uniform_int_distribution<ll> dist(l, r);
    return dist(rng);
}

// Function to generate a random number with specific properties
ll generate_value(int difficulty) {
    if (difficulty == 1) return randint(1, 10); // Easy
    if (difficulty == 2) return randint(1, 100); // Medium
    return randll(1, 1000000000); // Hard
}

int main(int argc, char** argv) {
    if (argc < 3) {
        cerr << "Usage: " << argv[0] << " <n> <difficulty> [seed]" << endl;
        cerr << "Difficulty: 1=easy, 2=medium, 3=hard" << endl;
        return 1;
    }
    
    int n = atoi(argv[1]);
    int difficulty = atoi(argv[2]);
    if (argc >= 4) rng.seed(atoi(argv[3]));
    
    // Generate M
    ll M;
    if (difficulty == 1) M = randint(1, 20);
    else if (difficulty == 2) M = randint(1, 1000);
    else M = randll(1, 1000000000);
    
    cout << n << " " << M << endl;
    
    // Generate g array
    vector<ll> g(n+1);
    if (difficulty == 1) {
        // For easy cases, use small numbers that form valid chains
        g[1] = randint(1, 5);
        for (int i = 2; i <= n; i++) {
            // Make sure g[i] divides some previous g
            int parent = randint(1, i-1);
            ll divisor = g[parent];
            vector<ll> divisors;
            for (ll d = 1; d*d <= divisor; d++) {
                if (divisor % d == 0) {
                    divisors.push_back(d);
                    if (d != divisor/d) divisors.push_back(divisor/d);
                }
            }
            g[i] = divisors[randint(0, (int)divisors.size()-1)];
        }
    } else {
        // For harder cases, more random but still ensure some validity
        g[1] = generate_value(difficulty);
        for (int i = 2; i <= n; i++) {
            // 70% chance to make a valid chain, 30% random
            if (randint(1, 10) <= 7) {
                int parent = randint(1, i-1);
                ll divisor = g[parent];
                vector<ll> divisors;
                for (ll d = 1; d*d <= divisor; d++) {
                    if (divisor % d == 0) {
                        divisors.push_back(d);
                        if (d != divisor/d) divisors.push_back(divisor/d);
                    }
                }
                g[i] = divisors[randint(0, (int)divisors.size()-1)];
            } else {
                g[i] = generate_value(difficulty);
            }
        }
    }
    
    for (int i = 1; i <= n; i++) {
        cout << g[i] << (i < n ? " " : "\n");
    }
    
    return 0;
}