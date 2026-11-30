#include "bits/stdc++.h"

using namespace std;

using pii = pair<int, int>;
const int dx[4] = {-1, 1, 0, 0}, dy[4] = {0,0,-1,1};
int N,M;
int H[103][103], arr[103][103];

class aQueue {
    pii arr[10003];
    
    int bg = 0, ed = 0;
    
public:
    void clear() {
        bg=ed=0;
    }
    
    void push(int x, int y) {
        arr[ed++] = {x,y};
    }
    
    pii pop() {
        return arr[bg++];
    }
    
    bool empty() {
        return bg==ed;
    }
} q, vis;

int f(int x0, int y0, int t) {
    q.clear();
    vis.clear();
    
    q.push(x0,y0);
    vis.push(x0,y0);
    arr[x0][y0] = t;
    bool flag = true;
    while(!q.empty()) {
        auto [x1,y1] = q.pop();
        for (int i=0; i<4; ++i) {
            int x = x1 + dx[i], y = y1 + dy[i];
            if (1 <= x && x<= N && 1<=y&&y<=M) {
                if (H[x][y] < t && arr[x][y] != t) {
                    vis.push(x,y);
                    arr[x][y] = t;
                    q.push(x,y);
                }
            } else {
                flag = false;
            }
        }
    }
    
    int ret = 0;
    if (flag) {
        while (!vis.empty()) {
            auto [x,y] = vis.pop();
            ret += t-H[x][y];
            H[x][y]=t;
        }
    }
    
    return ret;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    cin>>N>>M;
    
    priority_queue<pair<int,pii> > pq;
    for (int i=1; i<=N; ++i) {
        for (int j=1; j<=M; ++j) {
            cin>>H[i][j];
        }
    }
    
    int ans = 0;
    int t=10001;
    while(--t) {
        for (int i=1; i<=N; ++i) {
            for (int j=1; j<=M; ++j) {
                if (arr[i][j] != t && H[i][j]<t) {
                    ans += f(i,j,t);
                }
            }
        }
    }
    
    cout << ans << endl;
    
    return 0;
}
