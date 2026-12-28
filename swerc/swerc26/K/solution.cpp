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

constexpr ll INF = 1e18;
constexpr int MOD = 1e9+7;

int mul(int a, int b) {
    return (ll)a * b % MOD;
}

void solve(void) {
    int N; cin >> N;

    vec<vec<int>> M(N);
    for(int i = 0; i < N; ++i) {
        for(int k = 0; k < N; ++k) {
            int l = 0, r = N;
            while(r - l > 1) {
                int m = (l + r) / 2;

                if((ll)(i + 1) * (m + 1) < (ll)(k + 1) * MOD) {
                    l = m;
                } else {
                    r = m;
                }
            }

            M[i].emplace_back(r);
            if(r == N) break;
        }

    }

    vec<vec<int>> nxt(N);
    for(int i = 0; i < N; ++i) {
        nxt[i].emplace_back(0);
        for(int j = 0; j < M[i].size(); ++j) {
            nxt[i].emplace_back(M[i][j]);
        }
    }

    vec<ll> d(N, INF);
    priority_queue<
        tuple<ll, int, int>,
        vec<tuple<ll, int, int>>,
        greater<tuple<ll, int, int>>
    > q;

    set<int> alive;
    for(int i = 0; i <= N; ++i) {
        alive.emplace(i);
    }

    auto try_push = [&](ll l, int n) -> void {
        if(d[n] > l) {
            d[n] = l;
            q.emplace(l, n, -1);
        }
    };

    d[N - 1] = 0;
    q.emplace(0, N - 1, -1);

    while(alive.size() > 1) {
        auto [l, u, t] = q.top();
        q.pop();

        if(t < 0) {
            if(d[u] != l) continue;
            alive.erase(u);

            for(t = 0; t < M[u].size(); ++t) {
                q.emplace(l, u, t);
            }
        } else {
            int v = nxt[u][t] = *alive.lower_bound(nxt[u][t]);
            if(v < M[u][t]) {
                ll w = d[u] + mul(u + 1, v + 1);
                try_push(w, v);
                q.emplace(w, u, t);
            }

            if(nxt[u][t] < N) nxt[u][t] += 1;
        }
    }

    for(int i = 0; i < N - 1; ++i) {
        cout << d[i] << " ";
    }

    cout << lf;
}

int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int T; cin >> T;
    while(T--) solve();
}