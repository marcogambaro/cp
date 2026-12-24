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

struct Dsu {
    vec<int> t, minR, maxR, minL, maxL;
    int scc;

    Dsu(int N) {
        t = minL = maxL = minR = maxR = vec<int>(N, -1);
        scc = N;
    }

    int rep(int v) {
        if(t[v] < 0) return v;
        return t[v] = rep(t[v]);
    }

    void unite(int a, int b) {
        a = rep(a), b = rep(b);
        if(a == b) return;
        if(t[a] > t[b]) swap(a, b);
        minR[a] = min(minR[a], minR[b]);
        minL[a] = min(minL[a], minL[b]);
        maxR[a] = max(maxR[a], maxR[b]);
        maxL[a] = max(maxL[a], maxL[b]);
        t[a] += t[b];
        t[b] = a;
        scc--;
    }

    void upd(int i, int l, int r) {
        minL[i] = maxL[i] = l;
        minR[i] = maxR[i] = r;
    }
};

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int N; cin >> N;
    Dsu dsu(N);

    set<array<int, 3>> st1, st2;

    for(int i = 0; i < N; i++) {
        int l, r; cin >> l >> r;
        dsu.upd(i, l, r);

        for(auto it = st1.lower_bound({l, -1, i}); it != st1.end() && (*it)[1] <= r; it = st1.erase(it)) {
            st2.erase({dsu.maxR[(*it)[2]], dsu.minL[(*it)[2]], (*it)[2]});
            dsu.unite(i, (*it)[2]);
        }

        for(auto it = st2.lower_bound({r, -1, i}); it != st2.end() && (*it)[1] <= l; it = st2.erase(it)) {
            st1.erase({dsu.maxL[(*it)[2]], dsu.minR[(*it)[2]], (*it)[2]});
            dsu.unite(i, (*it)[2]);
        }

        int x = dsu.rep(i);
        st1.insert({dsu.maxL[x], dsu.minR[x], x});
        st2.insert({dsu.maxR[x], dsu.minL[x], x});

        cout << dsu.scc - N +i+1 << lf;
    }
}