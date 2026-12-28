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

struct func {
    ll m = 0, q = LLONG_MIN;

    ll operator()(ll x) {
        return m*x + q;
    }
};

struct LiChao {
    struct node {
        int l = 0, r = 0;
        func f;
    };
    ll rg = 2.5e12;

    vec<node> t;

    LiChao() {
        t.resize(2);
    }

    void push(int v) {
        if(t[v].l == 0) {
            t[v].l = t.size();
            t[v].r = t.size()+1;
            t.emplace_back();
            t.emplace_back();
        }
    }

    void add(int v, ll l, ll r, func f) {
        ll m = l + (r-l)/2;
        if(f(m) > t[v].f(m)) swap(f, t[v].f);
        if(r-l == 1) return;
        push(v);
        if(f(l) > t[v].f(l)) add(t[v].l, l, m, f);
        else                 add(t[v].r, m, r, f);
    }
    void add(func f) {
        add(1, -rg, rg, f);
    }

    ll get(int v, ll l, ll r, ll q) {
        ll m = l + (r-l)/2;
        if(r-l == 1) return t[v].f(q);
        if(q < m) return max(t[v].f(q), get(t[v].l, l, m, q));
        else      return max(t[v].f(q), get(t[v].r, m, r, q));
    }
    ll get(ll q) {
        return get(1, -rg, rg, q);
    }

    void reset() {
        t[1] = node();
        t.resize(2);
    }
};

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    ll N, M, C; cin >> N >> M >> C;
    vec<ll> V(N);
    for(auto &i: V) cin >> i;

    vec<ll> ans(N-M, LLONG_MIN);

    LiChao lct;

    for(int i = M; i < N; i++) {
        if(i%M == 0) lct.reset();
        lct.add({-i, V[i]*M});
        ans[i-M] = max(ans[i-M], lct.get(V[i]-V[i-M]));
    }

    lct.reset();
    for(int i = N-1; i >= 0; i--) {
        if(i%M == M-1) lct.reset();
        lct.add({-i, V[i]*M});
        if(i < N-M) ans[i] = max(ans[i], lct.get(V[i+M]-V[i]));
    }

    for(int i=0; i<ans.size(); i++) {
        cout << ans[i] + (V[i+M]-V[i])*i - V[i]*M + C*M << lf;
    }
}
