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

constexpr int ROOT = 256;
constexpr int LOG = 20;

vec<vec<int>> G;
vec<vec<int>> tour, up;
vec<int> par, dp, rf, tin, tout, depth;

bool anc(int a, int b) {
    if(a == -1 || b == -1) return 1;
    if(tin[a] <= tin[b] && tout[b] <= tout[a]) return 1;
    if(tin[b] <= tin[a] && tout[a] <= tout[b]) return 1;
    return 0;
}

int moveup(int v, int k) {
    for(int i=0; i<LOG && v != -1; i++) {
        if(k & (1 << i)) v = up[i][v];
    }
    return v;
}

int high(int a, int b) {
    if(depth[a] < depth[b]) return a;
    return b;
}

int lca(int l, int r) {
    l = tin[l], r = tin[r];
    if(l > r) swap(l, r);
    r++;

    int s = 31 - __builtin_clz(r-l);
    return high(tour[s][l], tour[s][r - (1<<s)]);
}

int dist(int a, int b) {
    int c = lca(a, b);
    return depth[a] + depth[b] - 2*depth[c];
}

int MD = 0;
map<pii, int> mp;
vec<int> sp;

int solve(int a, int b) {
    int c = lca(a, b);
    int d = dist(a, b);

    while(1) {
        if(anc(a, b)) return d;

        if(rf[a] != -1 && rf[b] != -1) {
            return min(d, mp[minmax(rf[a], rf[b])]);
        }

        int move = 0;
        if(depth[a] + dp[a] + depth[b] - 2*depth[c] > d) {
            b = moveup(b, depth[a] + dp[a] + depth[b] - 2*depth[c] - d);
            move = 1;
        }
        if(depth[b] + dp[b] + depth[a] - 2*depth[c] > d) {
            a = moveup(a, depth[b] + dp[b] + depth[a] - 2*depth[c] - d);
            move = 1;
        }

        if(!move) {
            d--;
            a = par[a], b = par[b];
        }
    }
}

void precomp(int v, int d) {
    bool leaf = 1;

    for(int u: G[v]) {
        if(u == par[v]) continue;
        leaf = 0;
        precomp(u, d+1);

        if(rf[v] == -1 && rf[u] != -1) {
            rf[v] = rf[u];
            d = 0;
        }
    }

    if(leaf && d > ROOT) {
        for(int u: sp) {
            mp[minmax(v, u)] = solve(v, u);
        }

        rf[v] = v;
        sp.push_back(v);
    }
}

/////////////////////////////////////////////////////////////////////////////////////

void init(int N, vector<int> A, vector<int> B) {
    G.resize(N);
    tour = vector(LOG, vec<int>(2*N));
    up = vector(LOG, vec<int>(N, -1));

    for(int i=0; i<N-1; i++) {
        G[A[i]].push_back(B[i]);
        G[B[i]].push_back(A[i]);
    }

    par = dp = tin = tout = depth = vec<int>(N, -1);
    vec<vec<pii>> W(N);

    auto dfs = [&](int v, int f, auto &&self) -> int {
        dp[v] = 0;

        for(int u: G[v]) {
            if(u == f) continue;
            int k = self(u, v, self);
            dp[v] = max(dp[v], k+1);

            W[v].emplace_back(k+1, u);
            sort(rall(W[v]));
            while(W[v].size() > 3) W[v].pop_back();
        }
        return dp[v];
    };

    auto dfs2 = [&](int v, int f, auto &&self) -> void {
        if(f != -1) {
            for(int i=0; i<W[f].size(); i++) {
                if(W[f][i].se == v) continue;

                W[v].emplace_back(W[f][i].fi + 1, f);
                sort(rall(W[v]));
                while(W[v].size() > 3) W[v].pop_back();
                break;
            }
        }
        else {
            W[v].emplace_back(0, -1);
            sort(rall(W[v]));
            while(W[v].size() > 3) W[v].pop_back();
        }

        for(int u: G[v]) {
            if(u == f) continue;
            self(u, v, self);
        }
    };

    auto dfs3 = [&](int v, int f, auto &&self) -> void {
        static int time = 0;
        par[v] = f;
        dp[v] = 0;
        tin[v] = time;
        tour[0][time++] = v;

        up[0][v] = par[v];

        for(int i=1; i<LOG; i++) {
            if(up[i-1][v] == -1) break;
            up[i][v] = up[i-1][up[i-1][v]];
        }

        for(int u: G[v]) {
            if(u == f) continue;
            depth[u] = depth[v]+1;
            self(u, v, self);
            dp[v] = max(dp[v], dp[u]+1);
            tour[0][time++] = v;
        }
        tout[v] = time;
    };

    dfs(0, -1, dfs);
    dfs2(0, -1, dfs2);

    int rt = 0;
    MD = 0;
    for(int i=0; i<N; i++) {
        if(W[i].size() < 3) continue;
        if(W[i][2].fi > MD) {
            MD = W[i][2].fi;
            rt = i;
        }
    }
    infof("rt = {}, MD = {}", rt, MD);

    depth[rt] = 0;
    dfs3(rt, -1, dfs3);

    for(int i=1; i<LOG; i++) {
        for(int l=0; l+(1<<i)<=2*N; l++) {
            tour[i][l] = high(tour[i-1][l], tour[i-1][l + (1 << (i-1))]);
        }
    }

    rf = vec<int>(N, -1);
    precomp(rt, 0);
}

int patrol(int X, int Y) {
    return min(MD, solve(X, Y));
}

#ifdef LOCAL
int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N, Q;
    std::cin >> N >> Q;

    std::vector<int> A(N - 1), B(N - 1);
    for (int i = 0; i < N - 1; i++)
        std::cin >> A[i] >> B[i];

    init(N, std::move(A), std::move(B));

    for (int i = 0; i < Q; i++) {
        int X, Y;
        std::cin >> X >> Y;
        std::cout << patrol(X, Y) << '\n';
    }
}
#endif