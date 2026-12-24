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

vec<vec<pii>> t;

void pull(int v) {
    int l = v*2, r = v*2+1;

    for(int dl = 0; dl <= 50; dl++) {
        int dm = dl + t[l][dl].fi - t[l][dl].se;

        if(dm >= 0) {
            t[v][dl] = {t[l][dl].fi+t[r][dm].fi, t[l][dl].se+t[r][dm].se};
        }
        else {
            dm /= -1;
            t[v][dl] = {t[l][dl].fi+t[r][dm].se, t[l][dl].se+t[r][dm].fi};
        }
    }
}

void build(int v, int l, int r, vector<int> &V) {
    if(r-l == 1) {
        t[v] = vec<pii>(51, {0, V[l]});
        return;
    }
    t[v] = vec<pii>(51);

    int m = (l+r)/2;
    build(v*2, l, m, V);
    build(v*2+1, m, r, V);
    pull(v);
}

void update(int v, int l, int r, int q, int x) {
    if(r-l == 1) {
        t[v] = vec<pii>(51, {0, x});
        return;
    }

    int m = (l+r)/2;
    if(q < m) update(v*2, l, m, q, x);
    else      update(v*2+1, m, r, q, x);
    pull(v);
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int N, Q; cin >> N >> Q;
    t.resize(N*4);

    vec<int> V(N);
    for(auto &i: V) cin >> i;
    reverse(all(V));
    build(1, 0, N, V);

    cout << min(t[1][0].fi, t[1][0].se) << lf;

    while(Q--) {
        int q, x; cin >> q >> x;
        update(1, 0, N, N-1-q, x);
        cout << min(t[1][0].fi, t[1][0].se) << lf;
    }
}
