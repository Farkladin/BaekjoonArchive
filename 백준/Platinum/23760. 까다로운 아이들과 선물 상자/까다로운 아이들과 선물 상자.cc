#include "bits/stdc++.h"
using namespace std;

const int sz = 1<<17;
int arr[sz<<1];
void add(int p, int dw) {
    p+=sz-1;
    arr[p] += dw;
    while(p>>=1) {
        arr[p] = arr[p*2] + arr[p*2+1];
    }
}

int W[100005], B[100005], NN;
bool query(int tar, int w) {
    if (tar <= 0) return false;
    int s=1, e=sz, pos = 1;
    while(s<e) {
        const int mid = (s+e)>>1, le = pos<<1, ri = le|1;
        
        if (arr[le] >= tar) {
            e = mid;
            pos = le;
        } else {
            tar -= arr[le];
            s = mid+1;
            pos = ri;
        }
    }
    
    if (arr[pos] > 0 && s >= w) {
        add(s,-1);
        if(s-w > 0) add(s-w,1);
        else --NN;
        return true;
    } else return false;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int N,M; cin>>N>>M; NN=N;
    for (int i=1; i<=N; ++i) {
        int c; cin>>c;
        add(c,1);
    }
    
    for (int i=1; i<=M; ++i) {
        cin >> W[i];
    }
    for (int i=1; i<=M; ++i) {
        cin >> B[i];
    }
    
    for (int i=1; i<=M; ++i) {
        if (!query(NN-B[i]+1, W[i])) {
            cout <<"0\n";
            return 0;
        }
    }
    
    cout <<"1\n";
    
    return 0;
}
