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

void solve() {
    int N, K; cin >> N >> K;

    vec<int> D(K);
    vec<vec<int>> G(N);

    for(auto &i: D) cin >> i;

    for(int i=0; i<N-1; i++) {
        int a, b; cin >> a >> b;
        a--, b--;
        G[a].push_back(b);
        G[b].push_back(a);
    }

    vec<vec<int>> ans(N);

    for(int i: D) {
        ans[i].reserve(ans[i].capacity() + 1);
    }

    vec<int> par(N, -1);
    vec<int> best(N, -1);
    vec<int> val(N);
    vec<vec<int>> atd(N);

    auto dfs = [&](int v, int d, auto &&dfs) -> int {
        atd[d].push_back(v);
        int s = 1;

        for(int u: G[v]) {
            if(u == par[v]) continue;
            par[u] = v;
            int su = dfs(u, d+1, dfs)+1;
            if(su > s) {
                best[v] = u;
                s = su;
            }
        }

        return s;
    };
    dfs(0, 0, dfs);

    auto dfs2 = [&](int v, auto &&dfs2) -> void {
        for(int u: G[v]) {
            if(u == par[v]) continue;

            if(u == best[v]) val[u] = val[v]+1;
            else             val[u] = 1;

            dfs2(u, dfs2);
        }
    };
    val[0] = 1;
    dfs2(0, dfs2);

    vec<int> lit(N);

    for(int i = N-1; i >= 0; i--) {
        sort(all(atd[i]), [&](int i, int j){return val[i] > val[j];});

        for(int v: atd[i]) {
            if(ans[i].size() == ans[i].capacity()) break;
            if(lit[v]) continue;

            ans[i].push_back(v);
            while(v != -1 && !lit[v]) {
                lit[v] = 1;
                v = par[v];
            }
        }

        while(ans[i].size() < ans[i].capacity()) {
            ans[i].push_back(atd[i][0]);
        }
    }

    for(int i=0; i<K; i++) {
        cout << ans[D[i]].back()+1 << " ";
        ans[D[i]].pop_back();
    }
    cout << lf;
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int T; cin >> T;
    while(T--) solve();
}
