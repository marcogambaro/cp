#include <bits/stdc++.h>
#include <cassert>
using namespace std;
#define lf "\n"
#define fi first
#define se second
#define _ << ' ' <<
#define all(x) begin(x),end(x)
#define rall(x) rbegin(x),rend(x)
#define ll long long
#define pll pair<ll, ll>
#define pii pair<int, int>
template<typename... Args>
using vec = vector<Args...>;
#ifdef LOCAL
bool DBG = 1;
#define infor(str, ...) do { print(stderr, str, ##__VA_ARGS__); } while(0)
#define infof(str, ...) do { println(stderr, str, ##__VA_ARGS__); } while(0)
#else
bool DBG = 0;
#define infor(...)
#define infof(...)
#endif
mt19937 timmy_loves_gambling(73);

int lancia(int x, int y);
int navi;
int m;

struct point{
	int x, y;
    int prio;
    bool dir;

    point(int a, int b, int c, bool d) {
        x = a, y = b, prio = abs(x-y), dir = d;
    }

    bool operator<(const point &o) const{
        if(x+y != o.x+o.y) return x+y < o.x+o.y;
        if(abs(x-y) != abs(o.x-o.y)) return abs(x-y) < abs(o.x-o.y);
        if(prio != o.prio) return prio<o.prio;
        else               return x < o.x;
    }
};

int mlancia(int x, int y, int s=0) {
	if(navi == 0) return -1;
	if(x >= m || y >= m) return s;
	int k = lancia(x, y);
	if(k == 0) navi--;
	return k;
}

int dist(point a, point b) {
    return max(abs(a.x - b.x), abs(a.y - b.y));
}

set<point> st;

array<int, 2> removal(point p, int r) { //remove points with dist < r and returns lowest x and y
    array<int, 2> res = {INT_MAX, INT_MAX};
    for(auto it = st.begin(); it != st.end(); ) {
        if(dist(p, *it) <= r) {
            res[0] = min(res[0], (*it).x);
            res[1] = min(res[1], (*it).y);
        }

        if(dist(p, *it) < r)  it = st.erase(it);
        else    ++it;
    }

    return res;
}

void insertion(point p) {
    if(p.x >= m || p.y >= m) return;
    st.insert(p);
    return;
}

void affonda(int N, int M) {
	navi = N;
	m = M;

    st.insert(point(0, 0, 1e9, 1));

    while(navi > 0) {
        auto it = st.begin();
        point p = *it;
        int r = mlancia(p.x, p.y);

        if(r == 0) {
            continue;
        }

        auto [xl, yl] = removal(p, r);
        insertion(point(xl, p.y+r, (int)timmy_loves_gambling(), 1));
        insertion(point(p.x+r, yl, (int)timmy_loves_gambling(), 0));
	}

    set<point> w;
    w.swap(st);
}

#ifndef EVAL
namespace {
    int N, M;
    vector<pair<int, int>> V;
    int queries = 0;
}

int lancia(int x, int y) {
    queries++;
    cout << queries << "-Lancia in (" << x << ", " << y << "): ";
    if (queries > 100 * N) {
        cout << "Too many queries" << endl;
        exit(0);
    }
    if (x < 0 || x >= M || y < 0 || y >= M) {
        cout << "Invalid query" << endl;
        exit(0);
    }

    if (!V.size()) return -1;

    int res = 1e9;
    for (int i = 0; i < (int)V.size(); i++) {
        res = min(res, max(abs(x - V[i].first), abs(y - V[i].second)));
        if (res == 0) {
            V.erase(V.begin() + i);
            break;
        }
    }
    cout << res << endl;
    return res;
}

int main() {
    int T;

    cin >> T;

    for (int t = 0; t < T; t++) {
        cin >> N >> M;

        queries = 0;
        V.resize(N);

        for (auto &[x, y]: V) cin >> x >> y;

        affonda(N, M);

        if (V.size()) {
            cout << "Not all boats have been sunk" << endl;
            exit(0);
        }
        cout << "Correct. " << queries << " queries." << endl;
    }

    return 0;
}
#endif