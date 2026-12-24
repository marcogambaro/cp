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

    vec<ll> V(N);
    for(auto &i: V) cin >> i;

    if(N == 1) {
        while(Q--) {
            ll k; cin >> k;
            if(V[0]%k == 0) cout << "YES" << lf;
            else   cout << "NO" << lf;
        }

        return 0;
    }

    sort(rall(V));
    ll a = V[0];
    ll b = V[1];
    ll s = accumulate(all(V), 0LL);

    vec<int> dp(a+73);

    for(ll k = 1; k < a; k = (a)/(a/k) +1) {
        infof("K = %d", k);
        ll z = a/k +1;
        ll g = a/z;
        ll g0 = g;

        for(int i = 1; i < N; i++) {
            g += V[i]/z;
        }

        for(int i = g0+1; i <= min(g, (ll)a+73-1); i++)
            dp[i] = 1;
    }

    while(Q--) {
        ll k; cin >> k;

        if(a <= k && k <= s) {
            cout << "YES\n";
            continue;
        }
        if(a%k == 0) {
            cout << "YES\n";
            continue;
        }
        if(k > s) {
            cout << "NO" << lf;
            continue;
        }

        ll z = a/k + 1;
        ll g = a/z;

        if(g > k) {
            cout << "NO" << lf;
            continue;
        }

        bool win = dp[k];
        if(!win) cout << "NO" << lf;
        else cout << "YES" << lf;
    }
}