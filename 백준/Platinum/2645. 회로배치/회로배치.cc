#include "bits/stdc++.h"

using namespace std;

int arr[55][55], dist[55][55];
pair<int,int> anc[55][55];
const int dx[4] = {-1,1,0,0}, dy[4] = {0,0,-1,1};
void f(int x1,int y1,int x2,int y2) {
    if(x1>x2) swap(x1,x2);
    if(y1>y2) swap(y1,y2);
    for (int x=x1; x<=x2; ++x) {
        for (int y=y1; y<=y2; ++y) {
            arr[x][y] = 1;
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    int n; cin>>n;
    int xa,ya,xb,yb; cin>>xa>>ya>>xb>>yb;
    int k; cin>>k;
    int m; cin>>m;
    while(m--) {
        int t; cin>>t;
        int x1,y1,x2,y2;cin>>x1>>y1;
        while(--t) {
            cin>>x2>>y2;
            f(x1,y1,x2,y2);
            x1=x2;y1=y2;
        }
    }
    
    fill(&(dist[0][0]), &(dist[0][0]) + 55*55, 1e9);
    dist[xa][ya] = arr[xa][ya]?k:1;
    
    using tri = array<int, 3>;
    priority_queue<tri> pq;
    pq.push(tri{-dist[xa][ya],xa,ya});
    while(!pq.empty()) {
        auto [wu,xu,yu] = pq.top(); pq.pop();
        if (dist[xu][yu] <- wu) continue;
        for (int i=0; i<4; ++i) {
            int x = xu + dx[i], y = yu + dy[i], w = arr[x][y]?k:1;
            if (1<=x && x<=n && 1<=y&&y<=n && dist[x][y] > w - wu) {
                dist[x][y] = w - wu;
                anc[x][y] = {xu,yu};
                pq.push(tri{wu-w, x, y});
            }
        }
    }
    
    cout << dist[xb][yb] << "\n";
    stack<pair<int,int> > stk({pair<int,int>{xb,yb}});
    while(anc[stk.top().first][stk.top().second].first) {
        auto [x,y] = anc[stk.top().first][stk.top().second];
        stk.emplace(x,y);
    }
    vector<pair<int,int> > ans = {stk.top()}; ans.reserve(n*n+3); stk.pop();
    ans.push_back(stk.top()); stk.pop();
    while(!stk.empty()) {
        auto [x,y] = stk.top(); stk.pop();
        auto it = ans.end(), jt = ans.end();
        --it; jt-=2;
        if (it->first == jt->first && jt->first == x) {
            ans.pop_back();
        } else if (it->second == jt->second && jt->second ==y) {
            ans.pop_back();
        }
        ans.emplace_back(x,y);
    }
    
    cout << ans.size();
    for (auto [x,y]:ans) cout <<" "<<x<<" "<<y;
    cout<<endl;
    return 0;
}
