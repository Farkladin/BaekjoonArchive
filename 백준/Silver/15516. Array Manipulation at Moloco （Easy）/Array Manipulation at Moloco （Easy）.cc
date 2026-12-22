#include "bits/stdc++.h"

using namespace std;

using ll = long long;

class FenwickTree {
    int n;
    vector<ll> arr;
    
public:
    FenwickTree(int size):n(size), arr(size+1,0) {}
    
    void add(int p, ll dx) {
        for (; p<=n; p+=p&-p) {
            arr[p] += dx;
        }
    }
    
    ll prefixSum(int pos) const {
        if (pos>n) return 0;
        ll ret = 0;
        for (; pos>0; pos-=pos&-pos) {
            ret += arr[pos];
        }
        return ret;
    }
    
    ll rangeSum(int le, int ri) const {
        if (le>ri || le > n || ri > n) return 0;
        return prefixSum(ri) - prefixSum(le-1);
    }
};

struct Data {
    int x,pos,i;
} arr[1000'005];


inline bool cmpx(const Data &a, const Data &b) {
    return a.x < b.x;
}

inline bool cmpi(const Data &a, const Data &b) {
    return a.i < b.i;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n; cin>>n;
    for (int i=1; i<=n; ++i) {
        cin >> arr[i].x;
        arr[i].i = i;
    }
    sort(arr+1,arr+1+n,cmpx);
    arr[0].x = -21e8;
    for (int i=1; i<=n; ++i) {
        if (arr[i-1].x < arr[i].x) {
            arr[i].pos = arr[i-1].pos + 1;
        } else {
            arr[i].pos = arr[i-1].pos;
        }
    }
    
    sort(arr+1,arr+1+n,cmpi);
    FenwickTree fw(n);
    
    
    for (int i=1; i<=n; ++i) {
        cout << fw.rangeSum(1,arr[i].pos-1) << "\n";
        fw.add(arr[i].pos, 1);
    }
    
    return 0;
}
