#include "bits/stdc++.h"

using namespace std;

class FenwickTree {
    int n;
    vector<int> arr;
    
public:
    FenwickTree(int size):n(size), arr(size+1,0) {}
    
    void add(int p, int dx) {
        for (; p<=n; p += p & -p) {
            arr[p] += dx;
        }
    }
    
    int prefixSum(int pos) const {
        if (pos > n) return 0;
        int ret = 0;
        for (; pos>0; pos -= pos & -pos) {
            ret += arr[pos];
        }
        
        return ret;
    }
    
    int rangeSum(int le, int ri) const {
        if (le > n || ri < n) return 0;
        return prefixSum(ri) - prefixSum(le-1);
    }
};

bool solve() {
    int N; cin>>N;
    if (!N) return false;
    map<string, int> mp;
    for (int i=1; i<=N; ++i) {
        string s; cin>>s;
        mp[s] = i;
    }
    
    FenwickTree fw(N);
    long long ans = 0;
    for (int i=1; i<=N; ++i) {
        string s; cin>>s;
        int cur = mp[s];
        ans += fw.rangeSum(cur+1,N);
        fw.add(cur, 1);
    }
    
    cout << ans << "\n";
    
    return true;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    while(solve());
    
    return 0;
}
