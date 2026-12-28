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

ll cross(pll a, pll b, pll c) {
    return(b.fi-a.fi)*(c.se-a.se) - (b.se-a.se)*(c.fi-a.fi);
}

void solve() {
    int N; cin >> N;

    vec<pll> V(N);
    for(auto &[x, y]: V) cin >> x >> y;

    vec<int> id(N);
    iota(all(id), 0);

    sort(all(id), [&](int i, int j){
        return V[i] < V[j];
    });

    sort(id.begin()+1, id.end(), [&](int i, int j){
        if(cross(V[id[0]], V[i], V[j]) == 0) {
            return V[i].fi+V[i].se < V[j].fi+V[j].se;
        }
        return cross(V[id[0]], V[i], V[j]) > 0;
    });

    vec<pii> ans;

    for(int i = 2; i < N; i++) {
        ans.emplace_back(id[1], id[0]);
        ans.emplace_back(id[1], id[i]);
        ans.emplace_back(id[i], id[1]);
    }

    cout << ans.size() << lf;
    for(auto [a, b]: ans) cout << a+1 _ b+1 _ lf;
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int T; cin >> T;
    while(T--) solve();
}
