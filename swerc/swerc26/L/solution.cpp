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
    infof("=============");

    int N; cin >> N;
    vec<ll> H(N), L(N);

    for(int i = 0; i < N; i++) cin >> H[i];
    for(int i = 0; i < N; i++) cin >> L[i];

    map<ll, ll> mh;
    map<ll, ll> mp;
    mp[1e18] = 0;
    mh[1e18] = 0;

    ll ans = 0;

    for(int i = 0; i < N; i++) {
        ll x = 0;

        auto it = mh.lower_bound(H[i]);

        if(it != mh.begin()) {
            it--;
            x = max(x, it->se);
        }

        auto it2 = mp.lower_bound(H[i]);

        if(it2 != mp.end()) {
            x = max(x, it2->se + L[i]);
        }
        ans = max(ans, x+L[i]);

        infof("{}", x);

        if(i == N-1) {
            cout << ans << lf;
            return;
        }

        mh[H[i]] = x + L[i];
        it = mh.find(H[i]);
        it++;
        while(it != mh.end()) {
            if(it -> se <= x + L[i]) it = mh.erase(it);
            else break;
        }

        mp[H[i]] = x;
        it2 = mp.find(H[i]);
        while(it2 != mp.begin()) {
            it2--;
            it2 = mp.erase(it2);
        }
    }
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int T; cin >> T;
    while(T--) solve();
}
