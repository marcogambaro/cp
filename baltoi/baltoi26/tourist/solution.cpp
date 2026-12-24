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

#define int long long

constexpr int mod = 1e9 + 7;
constexpr int LOG = 20;

int add(int a, ll b) {
    return (a+b+mod)%mod;
}
void chadd(int &a, ll b) {
    a = (a+b+mod)%mod;
}

int N, M, K;
vec<vec<int>> G, sp;
vec<int> tin, tout, depth, vis;
vec<vec<int>> tb;
set<pii> specials;

void dfs(int v, int f) {
    static int time = 0;
    vis[v] = 1;
    tin[v] = time;
    tb[0][time++] = v;

    for(auto &u: G[v]) {
        if(u == f) continue;
        if(vis[u]) {
            // extra edge
            sp[v].push_back(u);
            specials.insert({v, u});
        }
        else {
            depth[u] = depth[v]+1;
            dfs(u, v);
            tb[0][time++] = v;
        }
    }
}

int higher(int &a, int &b) {
    if(depth[a] < depth[b]) return a;
    return b;
}

void build() {
    for(int i = 1; i < LOG; i++) {
        for(int l = 0; l + (1<<i) <= 2*N; l++) {
            tb[i][l] = higher(tb[i-1][l], tb[i-1][l + (1 << (i-1))]);
        }
    }
}

int get_lca(int l, int r) {
    l = tin[l], r = tin[r];
    if(l > r) swap(l, r);
    r++;

    int s = 31 - __builtin_clz(r-l);
    return higher(tb[s][l], tb[s][r - (1 << s)]);
}

int dist(int a, int b) {
    int c = get_lca(a, b);
    return depth[a] + depth[b] - 2*depth[c];
}


signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> N >> M >> K;
    G.resize(N);
    sp.resize(N);
    tin = tout = depth = vis = vec<int>(N);
    tb = vector(LOG, vector<int>(N*2));

    for(int i = 0; i < M; i++) {
        int a, b; cin >> a >> b;
        a--, b--;
        G[a].push_back(b);
        G[b].push_back(a);
    }

    dfs(0, -1);
    build();

    vec<int> imp = {0, N-1}; // important nodes
    vec<int> ki = {0, N-1};
    vec<int> is_imp(N, -1);
    is_imp[0] = 0, is_imp[N-1] = 1;

    for(int i = 1; i < N-1; i++) {
        if(sp[i].size()) {
            imp.push_back(i);
            ki.push_back(i);
            is_imp[i] = imp.size()-1;
        }
    }

    sort(all(ki), [&](int &i, int &j){return tin[i] < tin[j];});
    for(int i = 1; i < ki.size(); i++) {
        int c = get_lca(ki[i], ki[i-1]);
        if(is_imp[c] == -1) {
            imp.push_back(c);
            is_imp[c] = imp.size()-1;
        }
    }

    vector dp = vector(imp.size(), vector(imp.size()+104, vec<int>(K+1)));
    vec<vec<array<int, 3>>> close(imp.size());
    vector dptot = vector(imp.size(), vec<int>(K+1));
    dp[0][0][0] = 1;

    int Tedge = 1;

    auto find = [&](int v, int f, int i, int d, auto &&find) -> void {
        for(auto &u: G[v]) {
            if(u == f) continue;
            if(specials.count({v, u})) continue;

            if(is_imp[u] != -1) {
                close[i].push_back({is_imp[u], Tedge, d});
                close[is_imp[u]].push_back({i, Tedge, d});
                Tedge++;
                find(u, v, is_imp[u], 1, find);
            }
            else {
                find(u, v, i, d+1, find);
            }
        }
    };
    find(imp[0], -1, 0, 1, find);

    for(int i = 0; i < imp.size(); i++) {
        int v = imp[i];

        for(auto &u: sp[v]) {
            if(u > v) continue;
            close[i].push_back({is_imp[u], Tedge, 1});
            close[is_imp[u]].push_back({is_imp[v], Tedge, 1});
            Tedge++;
        }
    }
    assert(Tedge < imp.size()+104);

    for(int t = 0; t < K; t++) {
        infof("---------");
        for(int i = 0; i < imp.size(); i++) {
            int v = imp[i];
            for(int j = 0; j < dp[i].size(); j++) {
                chadd(dptot[i][t], dp[i][j][t]);
            }

            infof("total ways for v = %d, t = %d: %d", v, t, dptot[i][t]);

            for(auto &[j, e, d]: close[i]) {
                assert(e > 0);

                if(t + d <= K)
                    chadd(dp[j][e][t+d], add(dptot[i][t], -dp[i][e][t]));
            }
        }
    }

    int ans = 0;
    for(int i=0; i<dp[1].size(); i++) {
        chadd(ans, dp[1][i][K]);
    }

    cout << ans << lf;
    return 0;
}
