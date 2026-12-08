#include "bits/stdc++.h"

using namespace std;

using ll=long long;
using pii=pair<int,int>;

#define fi first
#define se second

pii arr[500003];
int N;
int nxtIdx(int i){
    return i+1<=N?i+1:1;
}
int prevIdx(int i){
    return i-1>0?i-1:N;
}
int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    ll W,H;cin>>W>>H;
    cin>>N;
    int idx=0;
    for(int i=1;i<=N;i++){
        cin>>arr[i].fi>>arr[i].se;
        if(!idx&&(arr[i].fi==0||arr[i].se==0||arr[i].fi==W||arr[i].se==H))idx=i;
    }
    if(!idx){
        ll ans=W+H+W+H;
        for(int i=1;i<=N;i++){
            ans+=abs(arr[i].fi-arr[nxtIdx(i)].fi)+abs(arr[i].se-arr[nxtIdx(i)].se);
        }
        cout<<"1 "<<ans<<"\n";
        return 0;
    }
    
    bool flag=false,flag2=false;
    ll cur=0,mx=0;
    int cnt=0,st=0;
    for(int _=1;_<=N+1;_++,idx=nxtIdx(idx)){
        if(arr[idx].fi==0||arr[idx].se==0||arr[idx].fi==W||arr[idx].se==H){
            if(flag){
                if(!flag2){
                    if(arr[idx].fi==0&&arr[st].fi==0);
                    else if(arr[idx].se==0&&arr[st].se==0);
                    else if(arr[idx].fi==W&&arr[st].fi==W);
                    else if(arr[idx].se==H&&arr[st].se==H);
                    else goto skip;
                    
                    flag2=false;
                    st=idx;
                    cur=0;
                    continue;
                }
                skip:
                flag2=false;
                cur+=abs(arr[idx].fi-arr[prevIdx(idx)].fi)+abs(arr[idx].se-arr[prevIdx(idx)].se);
                
                if(arr[st].fi==0){
                    if(arr[idx].fi==0){
                        ll tmp=arr[st].se-arr[idx].se;
                        if(tmp<0)tmp+=H+W+H+W;
                        cur+=tmp;
                    }else if(arr[idx].se==0){
                        cur+=arr[st].se+arr[idx].fi;
                    }else if(arr[idx].fi==W){
                        cur+=arr[st].se+W+arr[idx].se;
                    }else if(arr[idx].se==H){
                        cur+=arr[st].se+W+H+W-arr[idx].fi;
                    }
                }else if(arr[st].fi==W){
                    if(arr[idx].fi==W){
                        ll tmp=arr[idx].se-arr[st].se;
                        if(tmp<0)tmp+=H+W+H+W;
                        cur+=tmp;
                    }else if(arr[idx].se==H){
                        cur+=H-arr[st].se+W-arr[idx].fi;
                    }else if(arr[idx].fi==0){
                        cur+=H-arr[st].se+W+H-arr[idx].se;
                    }else if(arr[idx].se==0){
                        cur+=H-arr[st].se+W+H+arr[idx].fi;
                    }
                }else if(arr[st].se==0){
                    if(arr[idx].se==0){
                        ll tmp=arr[idx].fi-arr[st].fi;
                        if(tmp<0)tmp+=H+W+H+W;
                        cur+=tmp;
                    }else if(arr[idx].fi==W){
                        cur+=W-arr[st].fi+arr[idx].se;
                    }else if(arr[idx].se==H){
                        cur+=W-arr[st].fi+H+W-arr[idx].fi;
                    }else if(arr[idx].fi==0){
                        cur+=W-arr[st].fi+H+W+H-arr[idx].se;
                    };
                }else if(arr[st].se==H){
                    if(arr[idx].se==H){
                        ll tmp=arr[st].fi-arr[idx].fi;
                        if(tmp<0)tmp+=H+W+H+W;
                        cur+=tmp;
                    }else if(arr[idx].fi==0){
                        cur+=arr[st].fi+H-arr[idx].se;
                    }else if(arr[idx].se==0){
                        cur+=arr[st].fi+H+arr[idx].fi;
                    }else if(arr[idx].fi==W){
                        cur+=arr[st].fi+H+W+arr[idx].se;
                    }
                }
                
                st=idx;
                mx=max(mx,cur);
                cur=0;
                cnt++;
            }else{
                cur=0;
                st=idx;
                flag=true;
                flag2=false;
            }
        }else{
            if(flag){
                flag2=true;
                cur+=abs(arr[idx].fi-arr[prevIdx(idx)].fi)+abs(arr[idx].se-arr[prevIdx(idx)].se);
            }
        }
    }
    
    cout<<cnt<<" "<<mx<<"\n";
    return 0;
}
