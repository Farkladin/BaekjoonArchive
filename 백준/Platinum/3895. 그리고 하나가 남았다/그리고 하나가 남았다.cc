#include "bits/stdc++.h"
using namespace std;

bool solve () {
    int N,K,m; cin>>N>>K>>m; // m 번째 제거 후 시작, 총 N개, K 번째 마다 제거
    if (N==0 && K==0 && m==0) return false;
    int ans=1;
    for(int i=2;i<=N;++i){
        int x=(K-1)%i+1;
        ans=(x+ans-1)%i+1;
    }
    
    cout<<(N*10000 - (K - m) + ans - 1)%N + 1<<"\n";
    return true;
}

int main(){
while (solve());
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    return 0;
}
