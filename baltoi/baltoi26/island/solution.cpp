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

constexpr int LOG = 20;

struct tree {
    vec<set<int>> G;
    vec<int> tin, d;
    vec<vec<int>> tour;
    int n;
    int time = 0;

    tree(int N) {
        n = N;
        G.resize(N*N);
        tin.resize(N*N);
        d.resize(N*N);
        tour = vector(LOG, vector<int>(N*N*2));
    }

    void dfs(int v, int f) {
        tin[v] = time;
        assert(time <= tour[0].size());
        tour[0][time++] = v;

        for(auto &u: G[v]) {
            if(u == f) continue;
            d[u] = d[v]+1;
            dfs(u, v);
            tour[0][time++] = v;
        }
    }
    int higher(int a, int b) {
        if(d[a] < d[b]) return a;
        return b;
    }
    void build() {
        for(int i=1; i<LOG; i++) {
            for(int l=0; l+(1<<i)<=2*n*n; l++) {
                tour[i][l] = higher(tour[i-1][l], tour[i-1][l+(1<<(i-1))]);
            }
        }
    }
    int get_lca(int l, int r) {
        l = tin[l], r = tin[r];
        if(l > r) swap(l, r);
        r++;
        int s = 31 - __builtin_clz(r-l);
        return higher(tour[s][l], tour[s][r - (1<<s)]);
    }
    int dist(int a, int b) {
        int c = get_lca(a, b);
        return d[a]+d[b]-2*d[c];
    }
};

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int N, Q;
    cin >> N >> Q;

    vec<int> grid(N*N);

    for(int i=0; i<N; i++) {
        string s; cin >> s;
        for(int j=0; j<N-1; j++) {
            if(s[j] == '#') {
                grid[i+j*N] = 1;
            }
        }
    }

    vec<int> c1(N*N), c2(N*N);
    int c = 0;
    for(int i=0; i<N; i++) {
        for(int j=0; j<N; j++) {
            if(grid[i + j*N]) {
                if(grid[i + j*N - 1]) c1[i+j*N] = c1[i+j*N-1];
                else c1[i+j*N] = c++;
            }
        }
    }
    c = 0;
    for(int i=0; i<N; i++) {
        for(int j=0; j<N; j++) {
            if(grid[i + j*N]) {
                if(grid[i + j*N - N]) c2[i+j*N] = c2[i+j*N-N];
                else c2[i+j*N] = c++;
            }
        }
    }

    tree t1(N), t2(N);

    for(int i=N; i<N*N; i++) {
        if(grid[i])
        if(grid[i-N]) t1.G[c1[i]].insert(c1[i-N]), t1.G[c1[i-N]].insert(c1[i]);
    }
    for(int i=1; i<N*N; i++) {
        if(grid[i])
        if(grid[i-1]) t2.G[c2[i]].insert(c2[i-1]), t2.G[c2[i-1]].insert(c2[i]);
    }

    t1.dfs(0, -1);
    t1.build();
    t2.dfs(0, -1);
    t2.build();

    for(int i=0; i<Q; i++) {
        int xa, xb, ya, yb;
        cin >> xa >> ya >> xb >> yb;
        xa--, ya--, xb--, yb--;

        int a = xa+ya*N;
        int b = xb+yb*N;

        cout << t1.dist(c1[a], c1[b]) + t2.dist(c2[a], c2[b]) << lf;
    }
}
