#include "bits/stdc++.h"
using namespace std;

using ull = uint64_t;

ull spf[100005];
vector<ull> primes;

const ull MAX = 100000;
void sieve() {
    primes.reserve(MAX>>3);
    for (ull i=2; i<=MAX; ++i) {
        if (spf[i] == 0) {
            spf[i] = i;
            primes.push_back(i);
        }
        
        for (ull p:primes) {
            if (p > spf[i] || 1LL * i * p > MAX) break;
            spf[i * p] = p;
        }
    }
}

vector<ull> factorize(ull target) {
    vector<ull> factors;
    for (ull p:primes) {
        if (target % p == 0) {
            factors.push_back(p);
            do{
                target /= p;
            }while(target % p == 0);
        }
    }
    
    if (target > 1) factors.push_back(target);
    
    return factors;
}

void solve() {
    ull n; cin>>n;
        
    ull ans = 0, tmp = n;
    auto factors = factorize(tmp);
    for (auto p:factors) {
        tmp = tmp - tmp / p; // Euler phi
    }
    if (!factors.empty()){
        ans += tmp;
    }
    
    if ((n & 1)==0) {
        tmp = n>>1;
        factors = factorize(tmp);
        for (auto p:factors) {
            tmp = tmp - tmp / p; // Euler phi
        }
        
        if (!factors.empty()){
            ans += tmp;
        }
    }
    
    cout << ans << "\n";
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    sieve();
    
    int T; cin>>T;
    while (T--) solve();
    
    return 0;
}
