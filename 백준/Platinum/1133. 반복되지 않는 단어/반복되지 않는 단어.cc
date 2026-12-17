#include "bits/stdc++.h"

using namespace std;

bool flag = false;
int K,N,A;
string s;
void f(int i) {
    for (char ch = 'A'; ch < 'A' + A; ++ch) {
        s[i-1] = ch;
        for (int l=1; K*l<=i; ++l) {
            int cnt = 1;
            string x = s.substr(i-l,l);
            for (int j=i-l-l; j>=0; j-=l) {
                string y = s.substr(j,l);
                if (x==y) ++cnt;
                else {
                    x=y;
                    cnt = 1;
                }
                
                if (cnt == K) {
                    goto AGAIN;
                }
            }
        }
        
        if (i == N) {
            flag = true;
            cout << s<< "\n";
            return;
        } else {
            f(i+1);
            if(flag) return;
        }
        AGAIN:{}
    }
    
    return;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    cin>>K>>N>>A;
    if (N==1) {
        cout <<"A";
        return 0;
    }
    s.resize(N, '*');
    s[0]='A';
    f(2);
    
    if (!flag) cout <<"-1\n";
    
    return 0;
}
