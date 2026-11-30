#include "bits/stdc++.h"

using namespace std;

char arr[200005];
int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    int N; cin>>N;
    for (int i=1; i<=N; ++i) cin >> arr[i];
    
    int s=0, k=0,l=0,r=1,N_4 = N>>2;
    vector<pair<int,int> >vp; vp.reserve(N);
    for (; r<=N; ++r) {
        if (arr[r] == 's') {
            ++s;
        }else {
            ++k;
        }
        
        while (l<r && (s > N_4 || k > N_4)) {
            ++l;
            if (arr[l] == 's') {
                --s;
            }else {
                --k;
            }
        }
        
        if (k==N_4 && s==N_4) {
            vp.emplace_back(l,r);
        }
    }
    
    if (vp.front().first == 0) {
        cout << "1\n" << vp.front().second <<"\n";
    } else if (vp.back().second == N) {
        cout << "1\n" << vp.back().first << "\n";
    } else {
        cout <<"2\n" <<vp.front().first <<" "<<vp.front().second <<"\n";
    }
    
    return 0;
}
