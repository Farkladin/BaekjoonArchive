#include "bits/stdc++.h"

using namespace std;

struct Data{
    int L, i;
} arr[1003];

inline bool cmp(const Data &a, const Data &b) {
    return a.L < b.L;
}

int trie[1000003][2], eos[1000003];
string ans[1003];
const int root = 0;
int iter = 0;

string insert(int len) {
    int cur = root;
    string s = "";
    function<int(int)> f = [&f, &s](int x)->int{
        int le = trie[x][0], ri = trie[x][1];
        if (eos[le] && eos[ri]) return 0;
        else if (le == 0) {
            s.push_back('0');
            return 1;
        } else if (ri == 0) {
            s.push_back('1');
            return 1;
        } else if (eos[le]) {
            s.push_back('1');
            int res = f(ri);
            if (res == 1) return 1;
            s.pop_back();
        } else if (eos[ri]) {
            s.push_back('0');
            int res = f(le);
            if (res == 1) return 1;
            s.pop_back();
        } else {
            int res;
            s.push_back('0');
            res = f(le);
            if (res == 1) return 1;
            
            s.back() = '1';
            
            res = f(ri);
            if (res == 1) return 1;
            s.pop_back();
        }
        
        return 0;
    };
    
    if (f(root) == 0) return "";
    s += string(len - s.size(), '0');
    
    for (auto ch : s) {
        int &nxt = trie[cur][ch-'0'];
        if (!nxt) nxt = ++iter;
        cur = nxt;
    }
    
    eos[cur] = 1;
    
    return s;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    int N; cin>>N;
    for (int i=1; i<=N; ++i) {
        cin >> arr[i].L;
        arr[i].i = i;
    }
    
    sort(arr+1, arr+1+N, cmp);
    for (int i=1; i<=N; ++i) {
        ans[arr[i].i] = insert(arr[i].L);
        if (ans[arr[i].i].empty()) {
            cout <<"-1\n";
            return 0;
        }
    }
    
    cout <<"1\n";
    for (int i=1; i<=N; ++i) {
        cout <<ans[i]<<"\n";
    }
    
    return 0;
}
