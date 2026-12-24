#include "bits/stdc++.h"

using namespace std;

using ll = long long;
const ll sz = 1 << 19;

class MaxSegTree {
    int n;
    vector<ll> arr;
    
public:
    MaxSegTree(int size): n(size), arr(sz<<1, LLONG_MIN >> 1) {}
    
    void update(ll p, ll x) {
        p += sz - 1;
        arr[p] = x;
        while (p>>=1) {
            arr[p] = max(arr[p<<1], arr[1|(p<<1)]);
        }
    }
    
    ll rangeMax(ll le, ll ri) {
        function<ll(ll,ll,ll,ll,ll)> f = [this, &f](ll S,ll E,ll s, ll e,ll p)->ll{
            if (S>e || s>E) return 0;
            if (S<=s && e<=E) return arr[p];
            const ll mid = (s+e)>>1;
            return max(f(S,E,s,mid,p<<1), f(S,E,mid+1,e,(p<<1)|1));
        };
        
        return f(le, ri, 1, sz, 1);
    }
};

struct Data {
    ll x, i, ci;
} arr[300003];

inline bool cmpx(const Data &a, const Data &b) {
    return a.x < b.x;
}

inline bool cmpi(const Data &a, const Data &b) {
    return a.i < b.i;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    int N; cin>>N;
    for (int i=1; i<=N; ++i) {
        cin >> arr[i].x;
        arr[i].i = i;
    }
    
    sort(arr+1, arr+1+N, cmpx);
    
    for (int i=1; i<=N; ++i) {
        arr[i].ci = arr[i-1].ci + (arr[i].x > arr[i-1].x);
    }
    
    sort(arr+1, arr+1+N, cmpi);
    
    MaxSegTree tree(N);
    for (int i=1; i<=N; ++i) {
        tree.update(arr[i].ci, tree.rangeMax(1, arr[i].ci-1) + arr[i].x);
    }
    
    cout << tree.rangeMax(1, N) << "\n";
    
    return 0;
}
