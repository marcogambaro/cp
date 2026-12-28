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

void die() {
    cout << "NO\n";
}

struct SatSolver {
    vec<vec<int>> G;

    int make_node() {
        int n = G.size();
        G.emplace_back();
        G.emplace_back();
        return n;
    }

    void clause(int a, int b) {
        G[a].push_back(b);
        G[b^1].push_back(a^1);
    }

    vec<int> magic() {
        vec<vec<int>> rG(G.size());

        for(int i=0; i<G.size(); i++) {
            for(int j: G[i]) {
                rG[j].push_back(i);
            }
        }

        vec<int> vis(G.size());

        auto dfs = [&](int v, vec<int> &ord, vec<vec<int>> &adj, auto &&dfs) -> void {
            if(vis[v]) return;
            vis[v] = 1;
            for(int u: adj[v]) {
                dfs(u, ord, adj, dfs);
            }
            ord.push_back(v);
        };

        vec<int> o;
        for(int i=0; i<G.size(); i++)
            dfs(i, o, G, dfs);

        reverse(all(o));
        fill(all(vis), 0);

        int time = 0;
        vec<int> comp(G.size());

        for(int v: o) {
            vec<int> oo;
            dfs(v, oo, rG, dfs);
            for(int u: oo) comp[u] = time;
            time++;
        }

        vec<int> ans(G.size());

        for(int i=0; i<G.size(); i+=2) {
            if(comp[i] == comp[i+1]) return {};
            if(comp[i] < comp[i+1]) ans[i+1] = 1;
            else                    ans[i] = 1;
        }

        return ans;
    }
};

void solve() {
    int N; cin >> N;

    vec<pii> V(N);
    for(auto &[x, y]: V) cin >> x >> y;

    map<int, vec<int>> mpx, mpy;

    for(auto [x, y]: V) {
        mpx[x].push_back(y);
        mpy[y].push_back(x);
    }

    SatSolver sat;

    map<pii, int> mpD, mpU, mpL, mpR;
    map<pii, pii> mD, mU, mL, mR;

    for(auto &[x, v]: mpx) {
        sort(all(v));
        if(v.size()%2) return die();

        int k = sat.make_node();

        for(int i=0; i<v.size(); i+=2) {
            mpD[{x, v[i]}] = k;
            mpU[{x, v[i]}] = k+1;
            mpD[{x, v[i+1]}] = k+1;
            mpU[{x, v[i+1]}] = k;
        }

        for(int i=0; i<v.size(); i++) {
            mU[{x, v[i]}] = {x, (i+1 == v.size() ? v[0] : v[i+1])};
            mD[{x, v[i]}] = {x, (i == 0 ? v.back() : v[i-1])};
        }
    }

    for(auto &[y, v]: mpy) {
        sort(all(v));
        if(v.size()%2) return die();

        int k = sat.make_node();

        for(int i=0; i<v.size(); i+=2) {
            mpL[{v[i], y}] = k;
            mpR[{v[i], y}] = k+1;
            mpL[{v[i+1], y}] = k+1;
            mpR[{v[i+1], y}] = k;
        }

        for(int i=0; i<v.size(); i++) {
            mR[{v[i], y}] = {(i+1 == v.size() ? v[0] : v[i+1]), y};
            mL[{v[i], y}] = {(i == 0 ? v.back() : v[i-1]), y};
        }
    }

    int XX = 0;

    for(auto &[x, vx]: mpx) {
        int YY = mpx.size()*2 - 2;

        for(auto &[y, vy]: mpy) {
            YY += 2;
            int kx = lower_bound(all(vx), y) - vx.begin();
            int ky = lower_bound(all(vy), x) - vy.begin();

            if(kx < vx.size() && vx[kx] == y) continue;
            sat.clause(XX+kx%2, YY+1-ky%2);
        }
        XX += 2;
    }

    vec<int> S = sat.magic();
    if(S.empty()) return die();
    cout << "YES\n";

    set<pii> vis;

    vec<vec<pii>> vq;
    vec<vec<char>> vqc;

    for(int i = 0; i < N; i++) {
        pii p = V[i];
        if(vis.count(p)) continue;

        vec<pii> q;
        vec<char> qc = {'-'};

        do {
            q.push_back(p);
            vis.insert(p);

            if(S[mpD[p]] && qc.back() != 'U') {
                qc.push_back('D');
                p = mD[p];
            }
            else if(S[mpU[p]] && qc.back() != 'D') {
                qc.push_back('U');
                p = mU[p];
            }
            else if(S[mpL[p]] && qc.back() != 'R') {
                qc.push_back('L');
                p = mL[p];
            }
            else if(S[mpR[p]] && qc.back() != 'L') {
                qc.push_back('R');
                p = mR[p];
            }
        } while(!vis.count(p));

        vq.push_back(q);
        vqc.push_back(qc);
    }

    cout << vq.size() << lf;
    for(int i=0; i<vq.size(); i++) {
        vec<pii> &q = vq[i];
        vec<char> &qc = vqc[i];

        cout << q.size() << " ";
        for(int j=0; j<q.size(); j++) {
            cout << q[j].fi _ q[j].se _ qc[j+1] _ "";
        }
        cout << q[0].fi _ q[0].se << lf;
    }
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int T; cin >> T;
    while(T--) solve();
}
