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
    ll a = 0, b = 0, m = 0;

    ll operator()(ll x) {
        return (x*m+a)/b;
    }
};

struct Tree {
    vec<func> t;
    vec<ll> mi;

    Tree(int N) {
        t = vec<func>(N*4);
        mi = vec<ll>(N*4);
    }

    void push(int v, int l, int m, int r) {
        if(t[v].b != 0) {
            t[v*2] = t[v*2+1] = t[v];
            mi[v*2] = t[v](m-1);
            mi[v*2+1] = t[v](r-1);
            t[v].b = 0;
        }
    }

    void pull(int v) {
        mi[v] = min(mi[v*2], mi[v*2+1]);
    }

    void build(int v, int l, int r, vec<int> &V) {
        if(r-l == 1) {
            mi[v] = V[l];
            return;
        }
        int m = (l+r)/2;
        build(v*2, l, m, V);
        build(v*2+1, m, r, V);
        pull(v);
    }

    void upd(int v, int l, int r, int ql, int qr, func f) {
        if(qr <= l || r <= ql) return;
        if(ql <= l && r <= qr) {
            t[v] = f;
            mi[v] = f(r-1);
            return;
        }
        int m = (l+r)/2;
        push(v, l, m, r);
        upd(v*2, l, m, ql, qr, f);
        upd(v*2+1, m, r, ql, qr, f);
        pull(v);
    }

    int next(int v, int l, int r, int q, ll k) {
        if(r <= q+1)  return -1;
        if(mi[v] > k) return -1;
        if(r-l == 1)  return l;
        int m = (l+r)/2;
        push(v, l, m, r);
        int c = next(v*2, l, m, q, k);
        if(c != -1) return c;
        return next(v*2+1, m, r, q, k);
    }

    ll get(int v, int l, int r, int q) {
        if(r-l == 1) return mi[v];
        int m = (l+r)/2;
        push(v, l, m, r);
        if(q < m) return get(v*2, l, m, q);
        else      return get(v*2+1, m, r, q);
    }
};

int N, Q;
Tree seg(0);
set<int> st;

void query(int l, int r) {
    while(l < r) {
        auto it = st.lower_bound(l);
        if(*it != l) {
            l = *it;
            continue;
        }

        ll a = seg.get(1, 0, N, l);

        int k = seg.next(1, 0, N, l, a);
        if(k == -1 || k >= r) break;

        ll b = seg.get(1, 0, N, k);

        seg.upd(1, 0, N, l+1, k, {k*a - l*b, k-l, b-a});
        while(*it < k) {
            it = st.erase(it);
        }
    }
}

void solve() {
    cin >> N >> Q;

    vec<int> V(N);
    for(auto &i: V) cin >> i;

    seg = Tree(N);
    seg.build(1, 0, N, V);

    for(int i=0; i<N-1; i++) {
        if(V[i] < V[i+1]) st.insert(i);
    }
    st.insert(N-1);

    while(Q--) {
        int l, r; cin >> l >> r;
        l--;
        query(l, r);
    }

    for(int i=0; i<N; i++) {
        cout << seg.get(1, 0, N, i) << " ";
    }
    cout << lf;
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int T; cin >> T;
    while(T--) solve();
}
