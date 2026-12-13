#include "bits/stdc++.h"

using namespace std;

using ll = long long;
class FenwickTree {
    int n;
    vector<ll> arr;
    
public:
    FenwickTree(int size):n(size), arr(size+1, 0) {}
    
    void add(int p, ll dx) {
        for (; p <= n; p += p & -p) {
            arr[p] += dx;
        }
    }
    
    ll prefixSum(int pos) const {
        if (pos > n) return 0;
        ll ret = 0;
        for (; pos > 0; pos -= pos & -pos) {
            ret += arr[pos];
        }
        
        return ret;
    }
    
    ll rangeSum(int le, int ri) const {
        if (le > n || ri > n) return 0;
        return prefixSum(ri) - prefixSum(le-1);
    }
};

struct Data {
    int x, y, z;
} arr[100005];

inline bool cmpx(const Data &a, const Data &b) {
    return a.x < b.x || (a.x==b.x && a.y < b.y);
}

inline bool cmpy(const Data &a, const Data &b) {
    return a.y < b.y;
}

int main(void) {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    int N; cin>>N;
    for (int i=1; i<=N; ++i) {
        cin >> arr[i].x;
        arr[i].y = i;
    }
    
    sort(arr+1, arr+1+N, cmpx);
    arr[0].x = -1e9;
    
    FenwickTree L(N), R(N);
    for (int i=1; i<=N; ++i) {
        if (arr[i].x > arr[i-1].x) {
            arr[i].z = i;
        } else {
            arr[i].z = arr[i-1].z;
        }
        R.add(arr[i].z, 1);
    }
    
    sort(arr+1, arr+1+N, cmpy);
    
    int cnt = 0;
    for (int i=1; i<=N; ++i) {
        int p = arr[i].z;
        ll lcnt = L.rangeSum(p+1, N), rcnt = R.rangeSum(p+1, N);
        if (lcnt > rcnt) swap(lcnt, rcnt);
        cnt += rcnt > (lcnt << 1);
        
        L.add(p, 1);
        R.add(p, -1);
    }
    
    cout << cnt << endl;
    
    return 0;
}
