#include "bits/stdc++.h"

using namespace std;

using ll = long long;

ll C[55];
void precalc() {
    C[0] = 1;
    for (int i=1;i<=50;++i){
        for(int j=0;j<i;++j) C[i] += C[j] * C[i-j-1];
    }
}

ll dp[55][55];

ll f(ll n, ll k) {
    ll &ret = dp[n][k];
    if (ret != -1) return ret;
    if (n==0) return k==0;
    
    ret = f(n-1,k+1);
    if (k>0) ret += f(n-1, k-1);
    
    return ret;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    precalc();
    ll N, K; cin>>N>>K; ++K;
    
    if (C[N>>1] < K) {
        cout <<"-1\n";
        return 0;
    }
    
    memset(dp, -1, sizeof(dp));
    (void)f(N,0);
    
    if (dp[N][0] < K) {
        cout <<"-1\n";
        return 0;
    }
    
    string ans="";
    ll t = 1;
    --N;
    while(N) {
        ll x = dp[N][t];
        if (x >= K) {
            ans.push_back('(');
            ++t;
        } else {
            ans.push_back(')');
            K -= x;
            --t;
        }
        --N;
    }
    cout << ans <<")\n";
    
    return 0;
}
