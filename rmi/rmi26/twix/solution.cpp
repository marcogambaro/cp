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

constexpr int e9 = 1e9;
int Z = 4;
vec<int> mds = {998244353, 998244853, e9 + 7, e9 + 9};

vec<vec<int>> hs;

void rando(int N) {
    hs.resize(Z, vec<int>(N+2));

    for(int z=0; z<Z; z++) {
        uniform_int_distribution<int> dist(1, mds[z]);

        for(int i=0; i<hs[z].size(); i++) {
            hs[z][i] = dist(timmy_loves_gambling);
        }
    }
}

struct qua {
    vec<ll> v;

    qua() {
        v.resize(Z, 0);
    }

    bool operator<(const qua &o) const {
        return v < o.v;
    }
};

qua operator+(qua &a, qua &b) {
    qua q;
    for(int i=0; i<Z; i++) {
        q.v[i] = (a.v[i] + b.v[i])%mds[i];
    }
    return q;
}

bool operator==(qua &a, qua &b) {
    for(int i=0; i<Z; i++) {
        if(a.v[i] != b.v[i]) return 0;
    }
    return 1;
}

qua operator*(qua &a, qua &b) {
    qua q;
    for(int i=0; i<Z; i++) {
        q.v[i] = (a.v[i] * b.v[i])%mds[i];
    }
    return q;
}

qua operator*(qua &a, ll b) {
    qua q;
    for(int i=0; i<Z; i++) {
        q.v[i] = (a.v[i] * b)%mds[i];
    }
    return q;
}

ll fe(ll b, ll e, ll m) {
    ll res = 1;
    while(e) {
        if(e&1) res = (res*b)%m;
        b = (b*b)%m;
        e >>= 1;
    }
    return res;
}

qua elevate(qua &a, ll e) {
    qua q;
    for(int i=0; i<Z; i++) {
        q.v[i] = fe(a.v[i], e, mds[i]);
    }
    return q;
}

long long count_equivalent(int M, vec<int> type, vec<int> value, vec<vec<int>> G, vec<int> root) {
    int N = type.size();
    rando(N);

    vec<int> is_root(N);
    for(int i: root) is_root[i] = 1;

    vec<qua> dp(N), dpb(N), dpc(N);
    map<qua, int> res;

    for(int i=0; i<N; i++) {
        if(type[i] == 0) { // FLAVOR
            for(int z=0; z<Z; z++) {
                dp[i].v[z] = hs[z][value[i]];
            }
            dpb[i] = dpc[i] = dp[i];
        }
        else if(type[i] == 1) { // BUNDLE
            fill(all(dp[i].v), 1);
            for(int j: G[i]) {
                dp[i] = dp[i] * dpb[j];
            }
            dpb[i] = dpc[i] = dp[i];
        }
        else if(type[i] == 2) { // CHOICE
            fill(all(dp[i].v), 0);
            for(int j: G[i]) {
                dp[i] = dp[i] + dpc[j];
            }
            dpb[i] = dpc[i] = dp[i];
        }
        else if(type[i] == 3) { // REPEAT
            dpb[i] = elevate(dpb[G[i][0]], value[i]);
            dpc[i] = dpc[G[i][0]] * value[i];
        }

        if(is_root[i]) {
            res[dp[i]]++;
        }
    }

    ll ans = 0;

    for(auto &[k, v]: res) {
        ans += (ll)(v-1)*v/2;
    }

    return ans;
}

#ifdef LOCAL
int main() {
    int M; cin >> M;

    int nodi = 0;

    vec<int> type, value,root;
    vec<vec<int>> children;

    for(int i=0; i<M; i++) {
        int N; cin >> N;

        for(int j=0; j<N; j++) {
            int t; cin >> t;
            type.push_back(t);

            if(t == 0) {
                int c; cin >> c;
                value.push_back(c);
                children.push_back({});
            }
            else if(t == 1) {
                int k; cin >> k;
                vec<int> ch(k);
                for(auto &q: ch) {
                    cin >> q;
                    q += nodi;
                }
                value.push_back(0);
                children.push_back(ch);
            }
            else if(t == 2) {
                int k; cin >> k;
                vec<int> ch(k);
                for(auto &q: ch) {
                    cin >> q;
                    q += nodi;
                }
                value.push_back(0);
                children.push_back(ch);
            }
            else if(t == 3) {
                int r, a; cin >> r >> a;
                a += nodi;
                value.push_back(r);
                children.push_back({a});
            }
        }

        root.push_back(N+nodi - 1);
        nodi += N;
    }

    cout << count_equivalent(M, type, value, children, root) << endl;
}
#endif
