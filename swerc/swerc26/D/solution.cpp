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

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int N, M, D; cin >> N >> M >> D;

    vec<vec<pll>> G(N);
    vec<ll> E(N);

    for(auto &i: E) cin >> i;

    for(int i=0; i<M; i++) {
        int a, b, c; cin >> a >> b >> c;
        a--, b--;
        G[a].push_back({b, c});
        G[b].push_back({a, c});
    }

    ll ans = -1e18;

    vec<int> id(N);
    vec<int> seen(N, -1);
    iota(all(id), 0);

    for(int att = 0; att < 50000; att++) {
        shuffle(all(id), timmy_loves_gambling);
        vec<vec<ll>> dp(D, vec<ll>(N, -1e18));

        dp[0] = E;

        for(int i = 0; i < N; i++) {
            int v = id[i];
            seen[v] = att;

            for(auto [u, d]: G[v]) {
                if(seen[u] != att) continue;

                for(int k = 0; k < D-1; k++) {
                    dp[k+1][v] = max(dp[k+1][v], dp[k][u] - d + E[v]);
                }
            }
        }

        ans = max(ans, *max_element(all(dp[D-1])));
    }

    if(ans <= -1e17) cout << "IMPOSSIBLE" << lf;
    else             cout << ans << lf;
}
