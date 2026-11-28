#include "bits/stdc++.h"

using namespace std;

using ll = int64_t;
ll dp[105][105][105][5];
ll p1,p2,p3, arr[103], brr[103], crr[103];
ll N, N_3;

ll f(ll x, ll y, ll z, ll last) {
    ll &ret = dp[x][y][z][last];
    if (ret != -1) return ret;
    
    if (x==p1 && y==p2 && z==p3) {
        ret = 0;
        return ret;
    }
    
    ret = 1e18;
    ll cur = 1;
    if (last==1) {
        cur = arr[x];
    } else if (last == 2) {
        cur = (N + brr[y] - N_3 - 1) % N + 1;
    } else if (last == 3){
        cur = (N + crr[z] - N_3 * 2 - 1) % N + 1;
    }
    
    if (x<p1) {
        ll tar = arr[x+1];
        ret = min(ret, f(x+1, y, z, 1) + min({abs(cur - tar), cur + N - tar, N - cur + tar}));
    }
    if (y<p2) {
        ll tar = (N + brr[y+1] - N_3 - 1) % N + 1;
        ret = min(ret, f(x, y+1, z, 2) + min({abs(cur - tar), cur + N - tar, N - cur + tar}));
    }
    if (z<p3) {
        ll tar = (N + crr[z+1] - N_3 * 2 - 1) % N + 1;
        ret = min(ret, f(x, y, z+1, 3) + min({abs(cur - tar), cur + N - tar, N - cur + tar}));
    }
    
    return ret;
}

int main () {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    memset(dp, -1, sizeof(dp));
    
    cin >>N;
    N_3 = N/3;
    cin>>p1;
    for (ll i=1; i<=p1; ++i) cin >> arr[i];
    cin>>p2;
    for (ll i=1; i<=p2; ++i) cin>> brr[i];
    cin>>p3;
    for (ll i=1; i<=p3; ++i) cin>>crr[i];
    
    cout << f(0,0,0,0) <<endl;
    return 0;
}
