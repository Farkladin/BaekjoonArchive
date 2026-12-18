#include "bits/stdc++.h"

using namespace std;

using ll = long long;
vector<int> xx[500005];

struct Data {
    ll x,y,v;
    Data(ll x=0,ll y=0,ll v=0):x(x),y(y),v(v){}
}arr[500005];

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    int N, C; cin>>N>>C;
    for (int i=1; i<=N; ++i) {
        auto &[x,y,v] = arr[i]; cin>>x>>y>>v;
        xx[x].push_back(i);
    }
    
    int cnt = 0;
    ll mx = 0, cur = 0;
    priority_queue<pair<ll,ll> > pq;
    for (ll W=0,H=100000; W<=100000; ++W) {
        for (auto ore:xx[W]) {
            if(arr[ore].y <= H) {
                pq.push({arr[ore].y,arr[ore].v});
                cur += arr[ore].v;
                ++cnt;
            }
        }
        
        while (H>=0 && cnt > C) {
            while (!pq.empty() && pq.top().first == H) {
                auto [y,v] = pq.top(); pq.pop();
                cur -= v;
                --cnt;
            }
            --H;
        }
        
        mx = max(mx, cur);
    }
    
    cout << mx << "\n";
    
    return 0;
}
