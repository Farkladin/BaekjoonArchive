#include "bits/stdc++.h"
using namespace std;

using ull = uint64_t;

ull spf[100005];

template<const ull MAX>
vector<ull> sieve() {
    vector<ull> primes; primes.reserve(MAX>>3);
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
    
    return primes;
}

vector<pair<ull,ull> > factorize(ull target) { // sieve first;
    vector<pair<ull,ull> > factors;
    
    while (target > 1) {
        if (factors.empty() || factors.back().first != spf[target]) {
            factors.emplace_back(spf[target], 1);
        } else {
            ++factors.back().second;
        }
        
        target /= spf[target];
    }
    
    return factors;
}

ull Legendre(ull n, ull p) {
    ull ret = 0;
    while (n) {
        n /= p;
        ret += n;
    }
    
    return ret;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    ull S, F, M; cin>>S>>F>>M;
    
    (void)sieve<100000>();
    ull ans = 1;
    for (ull k=M; k>1; --k) {
        auto factors = factorize(k);
        for (auto [p, mult] : factors) {
            ull cnt = Legendre(S+F, p) - Legendre(S, p) - Legendre(F, p);
            if (cnt < mult) goto NEXT;
        }
        ans = k;
        break;
        
        NEXT:{}
    }
    
    cout << ans << "\n";
    
    return 0;
}
