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

ll ans = 0;
vec<int> C, S;
int N, K;

struct Window {
    int l = 0, r = 0;
    vec<int> wh;
    set<pii> st1, st2;
    ll sumc = 0, sums = 0;

    Window() {
        wh.resize(N);
    }

    void balance() {
        while(st1.size() > K) {
            auto it = st1.begin();
            st2.insert(*it);
            wh[it->se] = 2;
            sums -= it->fi;
            st1.erase(it);
        }
        while(st1.size() < K && st2.size()) {
            auto it = prev(st2.end());
            st1.insert(*it);
            wh[it->se] = 1;
            sums += it->fi;
            st2.erase(it);
        }
    }

    void insert(int i) {
        sumc += C[i];
        st1.emplace(S[i], i);
        wh[i] = 1;
        sums += S[i];
        balance();
    }

    void remove(int i) {
        sumc -= C[i];
        if(wh[i] == 1) st1.erase({S[i], i}), sums -= S[i];
        else           st2.erase({S[i], i});
        wh[i] = 0;
        balance();
    }

    void move(int ql, int qr) {
        while(l > ql) insert(--l);
        while(r < qr) insert(r++);
        while(l < ql) remove(l++);
        while(r > qr) remove(--r);
    }

    ll get() {
        return sums - sumc;
    }
    int kel() {
        return st1.begin()->fi;
    }
};

struct Sg {
    vec<int> t;

    Sg() {
        t.resize(N*4, 2e9);
    }

    void push(int v) {
        for(int u=v*2; u<v*2+2; u++) {
            t[u] = min(t[u], t[v]);
        }
    }

    void upd(int v, int l, int r, int ql, int qr, int k) {
        if(qr <= l || r <= ql) return;
        if(ql <= l && r <= qr) {
            t[v] = min(k, t[v]);
            return;
        }
        int m = (l+r)/2;
        push(v);
        upd(v*2, l, m, ql, qr, k);
        upd(v*2+1, m, r, ql, qr, k);
    }

    void get(int v, int l, int r) {
        if(r-l == 1) {
            cout << (t[v] <= S[l]);
            return;
        }
        int m = (l+r)/2;
        push(v);
        get(v*2, l, m);
        get(v*2+1, m, r);
    }
};

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    cin >> N >> K;
    C.resize(N);
    S.resize(N);
    for(auto &i: C) cin >> i;
    for(auto &i: S) cin >> i;

    Window st;

    vec<int> optr(N);
    vec<ll> dpl(N, -1e18);

    auto dec = [&](int l, int r, int ql, int qr, auto &&dec) -> void {
        if(l == r) return;
        int m = (l+r)/2;

        for(int rr = max(ql, m+K-1); rr <= qr; rr++) {
            st.move(m, rr+1);
            if(st.get() >= dpl[m]) {
                dpl[m] = st.get();
                optr[m] = rr;
            }
        }

        dec(l, m, ql, optr[m], dec);
        dec(m+1, r, optr[m], qr, dec);
    };

    dec(0, N-K+1, 0, N-1, dec);

    ll ans = *max_element(all(dpl));
    cout << ans << lf;

    Sg seg;
    int r = 0;
    int l = 0;

    for(int i=0; i<N-K+1; i++) {
        if(dpl[i] != ans) continue;

        for(int j=max(i+K-1, r); j<=optr[i]; j++) {
            st.move(l, j+1);
            if(st.get() == ans)
                seg.upd(1, 0, N, l, j+1, st.kel());
        }

        l = i;
        for(int j=max(i+K-1, r); j<=optr[i]; j++) {
            st.move(l, j+1);
            if(st.get() == ans)
                seg.upd(1, 0, N, l, j+1, st.kel());
        }

        r = optr[i];
    }

    seg.get(1, 0, N);
    cout << lf;
}