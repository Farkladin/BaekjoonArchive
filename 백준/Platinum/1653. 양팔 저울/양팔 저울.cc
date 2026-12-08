#include "bits/stdc++.h"

using namespace std;

using ll=long long;

vector<ll> ans;
map<ll, vector<ll> > mp;
bool num[10], G[99999];
int bit[99999];

void f(int x){
    ll a=1, b=1e4, key=0, tmp=x;
    while(b){
        if(x/b==0){
            b/=10;
            a++;
            continue;
        }
        key+=tmp/b*a;
        a++;tmp%=b,b/=10;
    }
    mp[key].push_back(x);
}

bool g(int x){
    ll tmp=x;
    while(tmp){
        if(!num[tmp%10]&&tmp%10)return true;
        tmp/=10;
    }
    tmp=x;
    vector<bool>vb(10,false);
    while(tmp){
        if(vb[tmp%10]&&tmp%10)return true;
        vb[tmp%10]=true;
        tmp/=10;
    }
    return false;
}

ll h(int x){
    ll a=5, b=1e4, key=0, tmp=x;
    while(b){
        if(x/b==0){
            b/=10;
            a--;
            continue;
        }
        key+=tmp/b*a;
        a--;tmp%=b,b/=10;
    }
    return key;
}

bool match(int x,int y){
    return (bit[x]&bit[y])?false:true;
}

int main(){
    ans.push_back(0);
    int n;scanf("%d",&n);
    for(int i=1;i<=n;i++){
        int w;scanf("%d",&w);
        num[w]=true;
    }
    for(int i=1;i<=98765;i++){
        G[i]=g(i);
        if(G[i])continue;
        int a=i;
        while(a){
            if(a%10)bit[i]+=(1<<(a%10-1));
            a/=10;
        }
        f(i);
    }
    int cnt=0;;
    for(ll i=1;i<=98765;i++){
        if(G[i])continue;
        ll p=h(i);
        vector<ll>a=mp[p];
        for(int j=0;j<(int)a.size();j++){
            cnt++;
            if(match(i,a[j]))ans.push_back(i*100000+a[j]);
        }
    }
    sort(ans.begin(),ans.end());
    int k;scanf("%d",&k);
    if((int)ans.size()-1<k)printf("%lld",ans.back());else printf("%lld",ans[k]);
    return 0;
}
