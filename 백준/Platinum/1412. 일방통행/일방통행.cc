#include "bits/stdc++.h"

using namespace std;

int A[55][55], B[55][55], C[55][55];

int N;
bool mul() {
    memcpy(B, C, sizeof(C));
    for (int t=2; t<=N; ++t) {
        for (int i=1; i<=N; ++i) {
            for (int j=1; j<=N; ++j) {
                int sum = 0;
                for (int k=1; k<=N; ++k) {
                    sum += B[i][k] * C[k][j];
                }
                B[i][j] = sum > 0 ? 1 : 0;
            }
            if (B[i][i]) return true;
        }
    }
    
    return false;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    cin>>N;
    for (int i=1; i<=N; ++i) {
        for (int j=1; j<=N; ++j) {
            char c; cin>>c;
            A[i][j] = c=='Y';
        }
    }
    
    memcpy(C, A, sizeof(A));
    for (int i=1; i<=N; ++i) {
        for (int j=i+1; j<=N; ++j) {
            if (C[i][j] && C[j][i]) {
                C[j][i] = C[i][j] = 0;
            }
        }
    }
    
    if(mul()) {
        cout << "NO\n";
        return 0;
    }
    cout <<"YES\n";
    
    return 0;
}

/*
 10
 NYNYNNNNNN
 NNYNNNNNNN
 NNNYNNNNNN
 YNNNNNNNNN
 NNNNNNNNNN
 NNNNNNNNNN
 NNNNNNNNNY
 NNNNNNYNNN
 NNNNNNNYNN
 NNNNNNYNYN
 */
