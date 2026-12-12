#include "bits/stdc++.h"

using namespace std;

using ll = long long;
const ll modp = 9'999'991;

ll C[55][55];

struct BST{
    const int root;
    vector<pair<int,int> > G;
    vector<int> sub;
    vector<ll> ans;
    BST(int n, int root):root(root){
        G.resize(n+1);
        sub.resize(n+1);
        ans.resize(n+1, 1);
    }
    
    void insert(int x) {
        int u = root;
        while (1) {
            if (u > x) {
                if (G[u].first == 0) {
                    G[u].first = x;
                    return;
                } else {
                    u = G[u].first;
                }
            } else if (u < x) {
                if (G[u].second == 0) {
                    G[u].second = x;
                    return;
                } else {
                    u = G[u].second;
                }
            } else {
                return;
            }
        }
    }
    
    ll sol(vector<int> &arr) {
        for (auto x:arr) {
            insert(x);
        }
        
        for (auto it = arr.rbegin(); it != arr.rend(); ++it) {
            auto [le, ri] = G[*it];
            int n = sub[le], m = sub[ri];
            sub[*it] = n + m + 1;
            ans[*it] = C[n+m][n] * ans[le] % modp * ans[ri] %modp;
        }
        
        return ans[root];
    }
};

void solve() {
    int N; cin >> N;
    vector<int> arr(N);
    for(auto &x:arr) cin>>x;
    BST tree(N, arr.front());
    cout << tree.sol(arr) << "\n";
}

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    C[0][0] = 1;
    for (int i=1; i<=50; ++i) {
        C[i][0] = 1;
        for(int j=1; j<=i; ++j) {
            C[i][j] = (C[i-1][j-1] + C[i-1][j]) % modp;
        }
    }
    
    int T; cin>>T;
    while (T--) solve();
    
    return 0;
}
