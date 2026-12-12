#include "bits/stdc++.h"

using namespace std;

using ll = long long;
struct Point {
    ll x,y;
    Point(ll x=0, ll y=0):x(x),y(y){}
    bool operator<(const Point &rhs) const{
        return x<rhs.x || (x==rhs.x && y<rhs.y);
    }
    
    bool operator<=(const Point &rhs) const{
        return x<rhs.x || (x==rhs.x && y<=rhs.y);
    }
    
    bool operator==(const Point &rhs) const{
        return x==rhs.x && y==rhs.y;
    }
};

struct Line {
    Point p,q;
    Line(Point p = Point{}, Point q = Point{}):p(p),q(q){}
};

inline ll ccw(const Point &a, const Point &b, const Point &c) {
    ll cp = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    return cp > 0 ? 1 : (cp < 0 ? -1 : 0);
}

ll LSI(Line a, Line b) {
    ll c1 = ccw(a.p, a.q, b.p);
    ll c2 = ccw(a.p, a.q, b.q);
    ll c3 = ccw(b.p, b.q, a.p);
    ll c4 = ccw(b.p, b.q, a.q);
    ll ab = c1 * c2, ba = c3 * c4;
    if (c1==0 && c2==0 && c3==0 && c4==0) {
        if (a.q < a.p) swap(a.p, a.q);
        if (b.q < b.p) swap(b.p, b.q);
        
        if (b.p <= a.q && a.p <= b.q) {
            return (b.p == a.q || a.p == b.q) ? 1 : 3;
        } else return 0;
    }
    
    if (ab <= 0 && ba <= 0) {
        if (ab==0 || ba==0) return 1;
        return 2;
    }
    
    return 0;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int N; cin>>N;
    
    vector<Line> lines(N);
    for(auto &[p,q] : lines) {
        cin>>p.x>>p.y>>q.x>>q.y;
    }
    
    for (int i=0; i<N; ++i) {
        for (int j=0; j<N; ++j) {
            cout << LSI(lines[i], lines[j]);
        }
        cout<<"\n";
    }
    
    return 0;
}
