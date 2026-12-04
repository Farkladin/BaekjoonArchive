#include <iostream>
#include <vector>
#include <cstdint>
#include <cstdlib>

using namespace std;

using ll = long long;

class disjoint_set {
    vector<int> pos;
    vector<ll> weight;
    
    int find(int x) {
        int t = x;
        while (t != pos[t]) t = pos[t];
        while (x != pos[x]) {
            int tmp = x;
            x = pos[x];
            pos[tmp] = t;
        }
        
        return t;
    }
    
public:
    disjoint_set(size_t n):pos(n+1), weight(n+1) {
        for (int i=1; i<=n; ++i) pos[i] = i;
    }
    
    bool disjoint(int x, int y) {
        return find(x) != find(y);
    }
    
    ll sizeJoint(int x){
        return weight[find(x)];
    }
    
    void join(int x, int y) {
        x = find(x);
        while (y != pos[y]) {
            int tmp = y;
            y = pos[y];
            pos[tmp] = x;
        }
        
        if (x != y) {
            pos[y] = x;
            weight[x] += weight[y];
            weight[y] = 0;
        }
    }
};

constexpr ll mod = 1'000'000'007;

ll bellTr[5005][5005]; // bellTr[i][0] == bell[i] == \sum^i_{j=1} S(i,j)
void computeBellTriangle() {
    const int N = 5000;
    bellTr[0][0] = 1;
    for (int i=1; i<=N; ++i) {
        bellTr[i][0] = bellTr[i-1][i-1];
        for(int j=1; j<=i; ++j) {
            bellTr[i][j] = (bellTr[i][j-1] + bellTr[i-1][j-1]) % mod;
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int N,M; cin>>N>>M;
    disjoint_set S(N);
    
    computeBellTriangle();
    
    int cnt = N;
    while(M--) {
        int x,y; cin>>x>>y;
        if (S.disjoint(x,y)) {
            S.join(x,y);
            --cnt;
        }
        
        cout << bellTr[cnt][0] <<"\n";
    }
    
    return 0;
}
