#include "bits/stdc++.h"
using namespace std;
constexpr int n=1<<20;
struct Data{
    int x,idx;
}arr[n|3],tmp[n|3];
using ll=long long;
int ans[n|3];
bool solve(){
    int N;cin>>N;
    if (N==0) return false;
        for(int i=0;i<N;i++){
        cin>>arr[i].x;
        arr[i].idx=i;
    }
    fill(arr+N,arr+n,Data{INT_MAX, N});
    
    for(int k=2;k<=n;k<<=1){
        for(int j=0;j<n;j+=k){
            {
                const int t=k>>1;
                int i1=j,i2=j+t,i=j;
                while(i<j+k){
                    if(i1>=j+t)goto useRight;
                    if(i2>=j+k)goto useLeft;
                    if(arr[i1].x < arr[i2].x)goto useLeft;
                    else goto useRight;
                    
                    useLeft:{
                        tmp[i++]=arr[i1++];
                        continue;
                    }
                    useRight:{
                        ans[arr[i2].idx] += i1 - j;
                        tmp[i++]=arr[i2++];
                        continue;
                    }
                }
            }
            for(int i=j;i<j+k;i++){
                arr[i]=tmp[i];
            }
        }
    }
    
    for (int i=0; i<N; ++i) cout <<ans[i]<<"\n";
    return true;
}

int main() {
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    (void)solve();
    return 0;
}
