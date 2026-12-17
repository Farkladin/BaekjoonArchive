#include "bits/stdc++.h"

using namespace std;

using ll = long long;
const ll mod = 100003;

ll arr[30003], dp[30003];

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    int N; cin>>N;
    for (int i=1; i<=N; ++i) {
        cin>>arr[i];
    }
    
    dp[0] = 1;
    for (int i=1; i<=N; ++i) {
        for (int j=i; j>=1; --j) {
            dp[j] = (dp[j] + dp[j-1] * arr[i]) % mod;
        }
    }
    
    int Q; cin>>Q;
    while (Q--) {
        int K; cin>>K;
        cout << dp[K] << "\n";
    }
    
    return 0;
}
