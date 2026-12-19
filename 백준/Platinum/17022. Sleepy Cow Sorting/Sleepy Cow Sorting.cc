#include "bits/stdc++.h"

using namespace std;
int arr[100005];

const int sz = 1<<18;
int seg[sz<<1];

void add(int p,int dx) {
    p+=sz-1;
    seg[p] += dx;
    while(p>>=1) {
        seg[p] = seg[p*2] + seg[p*2+1];
    }
}

int sum(int S,int E,int s,int e,int pos) {
    if (S>e || s>E)return 0;
    if (S<=s && e<=E) return seg[pos];
    
    const int mid = (s+e)>>1;
    return sum(S,E,s,mid,pos*2) + sum(S,E,mid+1,e,pos*2+1);
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    int N; cin>>N;
    int cnt = 0;
    for (int i=1; i<=N; ++i) {
        cin>>arr[i];
        if (arr[i] > arr[i-1]) ++cnt;
        else cnt=1;
    }
    
    int n = N-cnt;
    cout << n << "\n";
    
    for (int i=n+1; i<=N; ++i) {
        add(arr[i],1);
    }
    
    for (int i=1; i<=n; ++i) {
        cout<< sum(1,arr[i]-1,1,sz,1) + n - i<<" ";
        add(arr[i],1);
    }
    cout <<"\n";
    
    return 0;
}
