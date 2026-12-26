#include "bits/stdc++.h"

using namespace std;

using ll = long long;

class WDSU {
    vector<ll> pos, car;
    ll sz;
    
public:
    WDSU(ll sz):sz(sz), car(sz+1, 1) {
        pos.resize(sz+1);
        for (ll i=1; i<=sz; ++i) pos[i]=i;
    }
    
    ll find(ll x) {
        ll t = x;
        while(t!=pos[t]) t = pos[t];
        while(x!=pos[x]) {
            ll tmp = x;
            x = pos[x];
            pos[tmp] = t;
        }
        return x;
    }
    
    void join(ll x, ll y) {
        x=find(x);
        while(y!=pos[y]) {
            ll tmp = y;
            y = pos[y];
            pos[tmp] = x;
        }
        if (x!=y) {
            pos[y] = x;
            car[x] += car[y];
            car[y] = 0;
        }
    }
    
    ll Card(ll x) {
        return car[find(x)];
    }
};

using tri = array<int,3>;
tri arr[100003];
int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    int N; cin>>N;
    for (int i=1; i<N; ++i) cin >> arr[i][1] >> arr[i][2] >> arr[i][0];
    
    sort(arr+1, arr+1+N, greater<tri>());
    
    ll ans = 0;
    WDSU dsu(N);
    for (int i=1; i<N; ++i) {
        auto [w,u,v] = arr[i];
        ans += dsu.Card(u) * dsu.Card(v) * w;
        dsu.join(u,v);
    }
    
    cout << ans << "\n";
    
    return 0;
}
