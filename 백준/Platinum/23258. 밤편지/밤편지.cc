#include "bits/stdc++.h"
using namespace std;

using ll = long long;

ll dist[333][333][333];

constexpr ll LL_INF = 1LL << 60;

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    int N,Q; cin>>N>>Q;
    
    for (int i=1; i<=N; ++i) {
        for (int j=1; j<=N; ++j) {
            cin >> dist[0][i][j];
            if (dist[0][i][j] == 0) dist[0][i][j] = LL_INF;
        }
    }
    
    for (int k=1; k<=N; ++k) {
        memcpy(&(dist[k][0][0]), &(dist[k-1][0][0]), sizeof(ll) * 333*333);
        for (int i=1; i<=N; ++i) {
            for (int j=1; j<=N; ++j) {
                dist[k][i][j] = min(dist[k][i][j], dist[k][i][k] + dist[k][k][j]);
            }
        }
    }
    
    
    while(Q--) {
        int C,s,e; cin>>C>>s>>e;
        ll ans = dist[C-1][s][e];
        ans = ans == LL_INF ? -1 : ans;
        if (s==e) {
            ans = 0;
        }
        cout << ans << "\n";
    }
    
    return 0;
}
