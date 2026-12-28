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

void solve() {
    int N; cin >> N;

    vec<string> S(N);
    vec<int> X(N), E(N);
    vec<int> ma(N), mi(N);

    for(int i = 0; i < N; i++) {
        cin >> S[i] >> X[i] >> E[i];
    }

    vec<int> id(N);
    iota(all(id), 0);
    sort(all(id), [&](int i, int j){
        return S[i] < S[j];
    });

    vec<int> vals;
    for(int i = 0; i < N; i++) {
        vals.push_back(X[i] + E[i]);
    }
    sort(all(vals));

    for(int i = 0; i < N; i++) {
        int j = upper_bound(all(vals), X[i] - E[i]) - vals.begin();
        mi[i] = N + 1 - j - (E[i] != 0);
    }

    vals.clear();
    for(int i = 0; i < N; i++) {
        vals.push_back(X[i] - E[i]);
    }
    sort(all(vals));

    for(int i = 0; i < N; i++) {
        int j = upper_bound(all(vals), X[i] + E[i]) - vals.begin();
        ma[i] = N + 1 - j;
    }

    for(int i = 0; i < N; i++) {
        cout << S[id[i]] _ ma[id[i]] _ mi[id[i]] << lf;
    }
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int T; cin >> T;
    while(T--) solve();
}
