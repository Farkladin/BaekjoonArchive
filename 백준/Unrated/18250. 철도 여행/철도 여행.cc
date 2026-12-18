#include "bits/stdc++.h"

using namespace std;

int deg[200003], vis[200003];
vector<int> G[200003];

int f(int x0){
    queue<int> q; q.push(x0);
    vis[x0] = 1;
    vector<int> nodes = {x0};
    while(!q.empty()) {
        auto u = q.front(); q.pop();
        for (auto v:G[u]) {
            if(!vis[v]) {
                vis[v]=1;
                nodes.push_back(v);
                q.push(v);
            }
        }
    }
    
    int cnt =0;
    for (auto u:nodes) {
        cnt += deg[u] & 1;
    }
    
    return max(0, cnt-1) >> 1;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    int N, M; cin>>N>>M;
    while (M--) {
        int u,v; cin>>u>>v;
        ++deg[u];
        ++deg[v];
        G[u].push_back(v);
        G[v].push_back(u);
    }
    
    int ans = 0;
    for (int i=1; i<=N; ++i) {
        if (deg[i]>0 && !vis[i]) ans += f(i) + 1;
    }
    
    cout << ans << "\n";
    
    return 0;
}
