#include "bits/stdc++.h"

using namespace std;

int mp[256];
char rmp[2] = {'T', 'H'};

/*
 HTH, THT -> 할 수 있는 작업 없음
 HTTTTH (T even) -> T/2
 HTTTH (T odd) -> HHH..HTH -> THHHHHH...H or H...HT 생성 가능
 TTTHH -> FALSE
 H : 0
 TT -> HH : 1
 THH -> TTT -> HHT (T) : 2
 THTT -> THHH -> TTTH -> HHTH (TH) : 3
 THTHH -> THTTT -> THHHT -> TTTHT -> HHTHT (THT) : 4
 THTHTT -> THTHHH -> THTTTH -> THHHTH -> TTTHTH -> HHTHTH (THTH) : 5
 */
void solve() {
    int N; cin >> N;
    
    long long cnt = 0;
    stack<char> stk;
    for (int i=0; i < N; ++i) {
        char c; cin>>c;
        if (stk.empty()) {
            if (c=='T') stk.push(c);
        } else {
            if (stk.top() == c) {
                cnt += stk.size();
                stk.pop();
            } else {
                stk.push(c);
            }
        }
    }
    
    cout << (stk.empty() ? cnt : -1) << "\n";
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    mp['T'] = 0;
    mp['H'] = 1;
    
    int T; cin>>T;
    while (T--) solve();
    
    return 0;
}
