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
        if (le > n || ri > n) return 0;
        return prefixSum(ri) - prefixSum(le-1);
    }
};

struct Data {
    int x,pos,h;
} arr[50005];

inline bool cmph(const Data &a, const Data &b) {
    return a.h < b.h;
}

inline bool cmpx(const Data &a, const Data &b) {
    return a.x < b.x;
}

map<int,int> mp;

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int N,D; cin>>N>>D;
    for (int i=1; i<=N; ++i) {
        cin >> arr[i].x >> arr[i].h;
    }
    sort(arr+1,arr+1+N,cmph);
    
    for (int i=1; i<=N; ++i) {
        if (arr[i-1].h < arr[i].h) {
            arr[i].pos = arr[i-1].pos + 1;
            mp[arr[i].h] = arr[i].pos;
        } else {
            arr[i].pos = arr[i-1].pos;
        }
    }
    
    sort(arr+1,arr+1+N,cmpx);
    FenwickTree fwR(N), fwL(N);
    int le=1,ri=1;
    for (;arr[1].x + D > arr[ri].x && ri<=N; ++ri) {
        fwR.add(arr[ri].pos, 1);
    }
    
    int cnt = 0;
    for (int i=1; i<=N; ++i) {
        fwL.add(arr[i].pos, 1);
        fwR.add(arr[i].pos, -1);
        while (arr[i].x > arr[le].x + D) {
            fwL.add(arr[le].pos, -1);
            ++le;
        }
        while (ri<=N && arr[i].x + D >= arr[ri].x) {
            fwR.add(arr[ri].pos,1);
            ++ri;
        }
        auto it = mp.lower_bound(arr[i].h<<1);
        if (it == mp.end()) continue;
        cnt += fwR.rangeSum(it->second, N) > 0 && fwL.rangeSum(it->second, N) > 0;
    }
    
    cout << cnt <<"\n";
    
    return 0;
}
