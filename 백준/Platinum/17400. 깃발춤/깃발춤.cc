#include "bits/stdc++.h"
using namespace std;

using ll = long long;
struct SegTree {
    static const int sz = 1<<19;
    vector<ll> arr;
    
    SegTree():arr(sz<<1){}
    
    void add(int p, ll dx) {
        p += sz -1;
        arr[p] += dx;
        while(p>>=1) {
            arr[p] = arr[p<<1] + arr[(p<<1)|1];
        }
    }
    
    ll sum(int le,int ri) {
        function<ll(int,int,int,int,int)> f = [this, &f](int S,int E,int s,int e, int p)->ll{
            if (S>e || s>E) return 0;
            if (S<=s && e<=E) return arr[p];
            const int mid = (s+e)>>1;
            return f(S,E,s,mid,p<<1) + f(S,E,mid+1,e,(p<<1)|1);
        };
        
        return f(le,ri,1,sz,1);
    }
};


int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int N, Q; cin>>N>>Q;
    SegTree Odd, Even;
    for (int i=1; i<=N; ++i) {
        ll c; cin>>c;
        if (i&1) Odd.add(i,c);
        else Even.add(i,c);
    }
    
    while (Q--) {
        int q; cin>>q;
        if (q==1) {
            int L,R; cin>>L>>R;
            cout << abs(Odd.sum(L,R) - Even.sum(L,R)) << "\n";
        } else {
            int p; ll dx; cin>>p>>dx;
            if (p&1) Odd.add(p, dx);
            else Even.add(p, dx);
        }
    }
    
    return 0;
}
