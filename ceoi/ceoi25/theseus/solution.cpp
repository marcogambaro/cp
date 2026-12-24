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

// I don't think this should work

vector<int> paint(int N, vector<pair<int,int>> ed, int T) {
    vec<vec<pii>> G(N);
    T--;

    for(int i=0; i<ed.size(); i++) {
        auto &[a, b] = ed[i];
        a--, b--;
        G[a].push_back({b, i});
        G[b].push_back({a, i});
    }

    vec<int> d(N, 1e9), C(N), go(N, -1);
    vec<vec<int>> dn(N);

    queue<int> q;
    d[T] = 0;
    q.push(T);
    dn[0].push_back(T);

    while(!q.empty()) {
        int v = q.front();
        q.pop();
        for(auto [u, i]: G[v]) {
            if(d[u] > d[v]+1) {
                d[u] = d[v]+1;
                q.push(u);
                dn[d[u]].push_back(u);
            }
        }
    }

    vec<int> ans(ed.size(), -1);
    auto direct = [&](int v, int u, int i, bool nogo = 0) -> void {
        ans[i] = v < u;
        if(nogo) return;
        if(go[v] == -1) go[v] = u;
        if((u - v + N)%N < (go[v] - v + N)%N) go[v] = u;
    };

    for(int i=0; i<ed.size(); i++) {
        auto [v, u] = ed[i];
        if(d[v] > d[u]) direct(v, u, i);
        if(d[u] > d[v]) direct(u, v, i);
    }

    vec<ll> prio(N);

    for(int i = N-1; i > 0; i--) {
        // gives a priority to each node
        for(auto &v: dn[i]) {
            prio[v] = -C[v] * 1e8 + v;
        }

        // edges must point towards lower - priority nodes.
        for(auto &v: dn[i]) {
            for(auto &[u, e]: G[v]) {
                if(d[u] != d[v])      continue;
                if(prio[v] > prio[u]) direct(v, u, e);
            }
        }

        //calculate C[v] of the new nodes
        sort(all(dn[i]), [&](int &i, int &j){return prio[i] > prio[j];});
        for(auto &v: dn[i]) {
            int u = go[v];
            if(d[v] == d[u]) C[u] = max(C[u], C[v]+1);
            else             C[u] = max(C[u], C[v]);
        }
    }

    return ans;
}

int travel(int n, int v, vector<pair<int,int>> neighbours) {
    set<int> a;

    for(auto [u, e]: neighbours) {
        if( (v < u) == (e) ) a.insert(u);
    }

    auto it = a.lower_bound(v);
    if(it == a.end()) it = a.begin();
    return *it;
}

#ifndef EVAL
int main() {
    int n, m, s, t;
    std::cin >> n >> m >> s >> t;

    std::vector<std::vector<std::pair<int,int>>> graph(n + 1);
    std::vector<std::pair<int, int>> edges(m);

    for(auto &[x, y] : edges) {
        std::cin >> x >> y;
    }

    std::vector<int> labels = paint(n, edges, t);

    for(int i = 0; i < m; i++) {
        auto [x, y] = edges[i];
        graph[x].emplace_back(y, labels[i]);
        graph[y].emplace_back(x, labels[i]);
    }

    int curr_node = s;
    int moves = 0;

    while(curr_node != t) {
        moves++;
        int next_node = travel(n, curr_node, graph[curr_node]);
        std::cout << "Moving from " << curr_node << " to " << next_node << "\n";
        curr_node = next_node;
    }

    std::cout << "Path length: " << moves << "\n";
    return 0;
}
#endif
