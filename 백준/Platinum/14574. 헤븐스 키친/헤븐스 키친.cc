#include "bits/stdc++.h"

using namespace std;

using ll = long long;
using tri = array<ll, 3>;

struct DSU {
    vector<ll> pos;
    ll sz;
    DSU(ll sz):sz(sz) {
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
        pos[y] = x;
    }
};

vector<ll> G[1003];
int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    ll N; cin >> N;
    
    vector<tri> edges; edges.reserve(N*N);
    vector<pair<ll,ll> > vp(N);
    
    for (auto &[P,C] : vp) {
        cin >> P >> C;
    }
    
    for (int i=0; i<N; ++i) {
        for (int j=i+1; j<N; ++j) {
            ll w = (vp[i].second + vp[j].second) / abs(vp[i].first - vp[j].first);
            edges.push_back({-w, i+1, j+1});
        }
    }
    
    sort(edges.begin(), edges.end());
    DSU S(N);
    
    ll ans = 0;
    
    vector<ll> cnt(N+1);
    ll mx=-1, idx = 0;
    for (auto &[w,u,v] : edges) {
        if (S.find(u) != S.find(v)) {
            ans -= w;
            S.join(u,v);
            G[u].push_back(v);
            G[v].push_back(u);
            ++cnt[u];
            ++cnt[v];
            if (mx < cnt[u]) {
                mx = cnt[u];
                idx = u;
            }
            if (mx < cnt[v]) {
                mx = cnt[v];
                idx = v;
            }
        }
    }
    
    stack<pair<ll,ll> > stk;
    queue<ll> q; q.push(idx);
    vector<ll> vis(N+1);
    vis[idx] = 1;
    while(!q.empty()) {
        auto u = q.front(); q.pop();
        for (auto v:G[u]) {
            if (vis[v]) continue;
            vis[v] = 1;
            stk.emplace(u,v);
            q.push(v);
        }
    }
    
    cout << ans <<"\n";
    
    while (!stk.empty()) {
        cout<<stk.top().first <<" "<<stk.top().second<<"\n";
        stk.pop();
    }
    return 0;
}
