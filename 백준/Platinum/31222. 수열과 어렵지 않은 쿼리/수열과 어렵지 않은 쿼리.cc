#include "bits/stdc++.h"

using namespace std;

const int sz = 1<<18;

struct Data {
    int le,ri;
} arr[sz<<1];
int brr[sz<<1];

void upd(int p, int x) {
    p += sz - 1;
    arr[p].le = arr[p].ri = x;
    brr[p] = 1;
    while(p>>=1) {
        const int le = p<<1, ri = (p<<1)|1;
        if (brr[le]==0) {
            arr[p] = arr[ri];
            brr[p] = brr[ri];
        } else if (brr[ri]==0) {
            arr[p] = arr[le];
            brr[p] = brr[le];
        } else {
            arr[p].le = arr[le].le;
            arr[p].ri = arr[ri].ri;
            brr[p] = brr[le] + brr[ri];
            if (arr[le].ri == arr[ri].le) {
                --brr[p];
            }
        }
    }
}

int res = 0;
Data reg;
void sum(int S,int E,int s,int e,int pos) {
    if (S>e || s>E)return;
    if (S<=s && e<=E) {
        if (brr[pos] && res && reg.ri == arr[pos].le) {
            --res;
        }
        if (res == 0) reg.le = arr[pos].le;
        reg.ri = arr[pos].ri;
        res += brr[pos];
        
        return;
    }
    const int mid = (s+e)>>1;
    sum(S,E,s,mid,pos*2);sum(S,E,mid+1,e,pos*2+1);
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    int n, q; cin>>n>>q;
    for (int i=1; i<=n; ++i) {
        int A; cin>>A;
        upd(i,A);
    }
    
    while(q--) {
        int qu, fi, se;
        cin>>qu>>fi>>se;
        if (qu==1) {
            upd(fi,se);
        }else {
            res = 0;
            reg.le = 0; reg.ri=0;
            sum(fi,se,1,sz,1);
            cout << res << "\n";
        }
    }
    
    return 0;
}
