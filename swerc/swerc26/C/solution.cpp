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

int N;
vec<vec<int>> G;

pii tri(int v, int f, int K) {
    multiset<int> st;
    int ok = 0;

    for(int u: G[v]) {
        if(u == f) continue;
        auto [oku, ru] = tri(u, v, K);

        ok += oku;
        if(ru == K) ok++;
        else st.insert(ru);
    }

    int ma = 0;

    while(!st.empty()) {
        auto it = st.begin();
        int x = *it;
        st.erase(it);

        auto it2 = st.lower_bound(K - x);

        if(it2 != st.end()) {
            st.erase(it2);
            ok++;
        }
        else {
            ma = max(x, ma);
        }
    }

    return {ok, ma+1};
}

void solve() {
    cin >> N;
    G.assign(N, {});

    for(int i = 0; i < N-1; i++) {
        int a, b; cin >> a >> b;
        --a, --b;
        G[a].push_back(b);
        G[b].push_back(a);
    }

    int l = 0, r = 19;

    while(r - l > 1) {
        int m = (l+r)/2;

        if(tri(0, -1, 1 << m).fi > 0) l = m;
        else r = m;
    }

    cout << l _ tri(0, -1, 1 << l).fi << lf;
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int T; cin >> T;
    while(T--) solve();
}
