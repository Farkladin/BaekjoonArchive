#include "bits/stdc++.h"

using namespace std;

vector<int> G[4004];
int A[1003],anc[1003],cnt=0,dist[4003];
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    int n;cin>>n;
    cnt=n;
    for(int i=1;i<=n;i++)anc[i]=i;
    for(int i=1;i<n;i++)cin>>A[i];
    while(1){
        bool stop=true;
        for(int i=1;i<n;i++){
            if(A[i]==2){
                stop=false;
                A[i-1]--;
                A[i+1]--;
                for(int j=1,k=1;j<2*n-cnt;j++,k++){
                    if(k==i)k++;
                    A[j]=A[k];
                }
                cnt++;
                G[cnt].push_back(anc[i]);
                G[cnt].push_back(anc[i+1]);
                G[anc[i]].push_back(cnt);
                G[anc[i+1]].push_back(cnt);
                anc[i]=cnt;anc[i+1]=anc[i+2];
                for(int j=i+1,k=i+2;j<=2*n-cnt;j++,k++)anc[j]=anc[k];
                break;
            }
        }
        if(stop)break;
    }
    
    int u,v;cin>>u>>v;
    queue<int>q;q.push(u);
    dist[u]=1;
    while(!q.empty()){
        int x=q.front();q.pop();
        for(int y:G[x]){
            if(!dist[y]){
                dist[y]=dist[x]+1;
                q.push(y);
            }
        }
    }
    cout<<dist[v]-1;
    return 0;
}
