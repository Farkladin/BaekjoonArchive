/*
 기댓값 최대화:
 같은 눈 3개 : 무조건 stop이 이득
 같은 눈 2개 :
    x y y : gain = (1/6) * (10000 + y*1000) - (1/6) * (1000 + y*100)
    y x y : gain = (1/6) * (1000 + x*100) - (5/6) * (1000 + y*100) + 나머지 (100 * z 의 기댓값)
    y y x : 위와 동일
 
 모두 다른 눈:
    x y z : gain = y 같을 떄, z같을 때, 다 다를 경우
 
 - 어차피 눈은 [1,6]
 - dp[i][x][y][z] : "i 번 던짐, 이전에 나온게 x, y, z일 때 앞으로 최선의 선택을 했다면 얻을 수 있는 상금의 기댓값"
 */

#include "bits/stdc++.h"

using namespace std;

double dp[1005][10][10][10];
int vis[1005][10][10][10];

double eval(int a, int b, int c) {
    if (a>b) swap(a,b);
    if (b>c) swap(b,c);
    if (a>b) swap(a,b);
    
    if (a==c) {
        return static_cast<double>(10000 + a*1000);
    } else if (a==b) {
        return static_cast<double>(1000 + a*100);
    } else if (b==c) {
        return static_cast<double>(1000 + b*100);
    } else {
        return static_cast<double>(c*100);
    }
}

int N;
double f(int i, int x, int y, int z) {
    double &ret = dp[i][x][y][z];
    if (vis[i][x][y][z]) return ret;
    vis[i][x][y][z] = 1;
    
    if (i==0) {
        double sum = 0;
        for (int j=1; j<=6; ++j) {
            sum += f(1, 0, 0, j);
        }
        ret = sum / 6;
    } else if (i==1) {
        double sum = 0;
        for (int j=1; j<=6; ++j) {
            sum += f(2, 0, z, j);
        }
        ret = sum / 6;
    } else if (i==2) {
        double sum = 0;
        for (int j=1; j<=6; ++j) {
            sum += f(3, y, z, j);
        }
        ret = sum / 6;
    } else {
        if (i==N) {
            ret= eval(x,y,z);
        } else {
            double sum = 0;
            for (int j=1; j<=6; ++j) {
                sum += f(i+1, y, z, j);
            }
            sum /= 6;
            ret = max(eval(x, y, z), sum);
        }
    }
    
    return ret;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    cin>>N;
    cout << fixed << setprecision(10) << f(0, 0, 0, 0) << endl;
    
    return 0;
}
