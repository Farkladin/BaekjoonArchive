#include "bits/stdc++.h"

using namespace std;

vector<vector<pair<int8_t, int> > > G;
static const int root = 0;

int Suit(char x) {
    switch (x) {
        case 'C': return 0;
        case 'D': return 1;
        case 'H': return 2;
        case 'S': return 3;
        default: return -1;
    }
}

int Value(string x) {
    if (x.size() == 3) return 10;
    switch (x[0]) {
        case 'A': return 1;
        case 'J': return 11;
        case 'Q': return 12;
        case 'K': return 13;
        default: return x[0] - '0';
    }
}

bool solve() {
    int n; cin>>n;
    if (n==0) return false;
    G.clear();
    G.resize(100000);
    int iter = 0;
    
    vector<int> vec; vec.reserve(100000);
    while (n--) {
        int m; cin>>m;
        vec.clear();
        while (m--) {
            string s; cin>>s;
            vec.push_back(Suit(s.back())*13 + Value(s));
        }
        
        reverse(vec.begin(), vec.end());
        
        int cur = root;
        for (auto x : vec) {
            for (auto [ch, v] : G[cur]) {
                if (x == ch) {
                    cur = v;
                    goto Next;
                }
            }
            
            G[cur].emplace_back(x, ++iter);
            cur = iter;
            Next:{}
        }
    }
    
    cout << iter << "\n";
    
    return true;
}
int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    while(solve());
}
