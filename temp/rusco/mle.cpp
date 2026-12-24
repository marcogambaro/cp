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

    // Max flow - min cost: do spfa two times
    int N, M; cin >> N >> M;

    vec<vec<pii>> G(N*M*2);
    vec<int> ed;
    vec<int> cost;

    for(int i=0; i<N; i++) {
        for(int j=0; j<M; j++) {
            int n = i*M+j;
            int x; cin >> x;

            G[n].push_back({n+N*M, (int)ed.size()});
            G[n+N*M].push_back({n, (int)ed.size()+1});
            ed.push_back(1);
            ed.push_back(0);
            cost.push_back(-x);
            cost.push_back(x);

            if(i != N-1) {
                G[n+N*M].push_back({n+M, (int)ed.size()});
                G[n+M].push_back({n+N*M, (int)ed.size()+1});
                ed.push_back(1);
                ed.push_back(0);
                cost.push_back(0);
                cost.push_back(0);
            }

            if(j != M-1) {
                G[n+N*M].push_back({n+1, (int)ed.size()});
                G[n+1].push_back({n+N*M, (int)ed.size()+1});
                ed.push_back(1);
                ed.push_back(0);
                cost.push_back(0);
                cost.push_back(0);
            }
        }
    }
    ed[0] = 2;
    ed[ed.size()-2] = 2;

    queue<int> q;
    vec<bool> inq(N*M*2);
    vec<pii> from(N*M*2);
    vec<ll> d(N*M*2);

    auto spfa = [&]() -> void {
        fill(all(d), 1e18);
        q.push(0);
        d[0] = 0;

        while(!q.empty()) {
            int v = q.front();
            q.pop();
            inq[v] = 0;

            for(auto [u, e]: G[v]) {
                if(!ed[e]) continue;

                if(d[u] > d[v]+cost[e]) {
                    d[u] = d[v]+cost[e];
                    from[u] = {v, e};
                    if(!inq[u]) {
                        q.push(u);
                        inq[u] = 1;
                    }
                }
            }
        }
    };

    ll ans = 0;

    for(int q=0; q<2; q++) {
        spfa();
        ans += d[N*M*2 - 1];
        int v = N*M*2 - 1;

        while(v) {
            ed[from[v].se] -= 1;
            ed[from[v].se ^ 1] += 1;
            v = from[v].fi;
        }
    }

    cout << -ans << lf;
}
