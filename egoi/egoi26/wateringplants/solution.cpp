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
    cin.tie(0), cout.tie(0);

    int N, Q; cin >> N >> Q;

    vec<vec<pii>> V(N);
    vec<int> ans(N);
    vec<int> last(N, -1);

    for(int i = 0; i < N; i++) {
        int x; cin >> x;
        V[i].emplace_back(-100, x);
    }

    for(int q = 0; q < Q; q++) {
        char t; cin >> t;
        if(t == '!') {
            int i, k; cin >> i >> k;
            V[i].emplace_back(q, k);
        }
        else {
            int p; cin >> p;

            if(p == 0) {
                cout << 0 << lf;
                continue;
            }

            int a = upper_bound(all(V[p]), make_pair(last[p], -1))-V[p].begin();
            int b = upper_bound(all(V[p-1]), make_pair(last[p], -1))-V[p-1].begin();
            a--, b--;

            while(1) {
                int nt = q;
                if(a < V[p].size()-1) nt = min(nt, V[p][a+1].fi);
                if(b < V[p-1].size()-1) nt = min(nt, V[p-1][b+1].fi);

                if(V[p][a].se < V[p-1][b].se) {
                    ans[p] += nt - last[p];
                }

                last[p] = nt;
                bool cnt = 0;
                if(a < V[p].size()-1 && V[p][a+1].fi == nt)     a++, cnt =1;
                if(b < V[p-1].size()-1 && V[p-1][b+1].fi == nt) b++, cnt =1;

                if(!cnt) break;
            }

            cout << ans[p] << lf;
        }
    }
}