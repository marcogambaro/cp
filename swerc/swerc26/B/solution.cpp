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

vec<int> primes;

void solve() {
    ll N; cin >> N;
    ll ans = 1;

    for(int i: primes)
        if(N%i == 0) ans = max(ans, N/i);

    if(N >= 31 && N%6 == 1) {
        ans = max(ans, 3 + (N-31)/6);
    }
    if(N >= 31 && N%10 == 1) {
        ans = max(ans, 3 + (N-31)/10);
    }

    if(N >= 41 && N%6 == 5) {
        ans = max(ans, 4 + (N-41)/6);
    }

    cout << ans << lf;
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int K = 1e5;
    vec<int> isp(K, 1);

    for(int i = 2; i < K; i++) {
        if(!isp[i]) continue;
        primes.push_back(i);
        for(int j = i+i; j < K; j += i) {
            isp[j] = 0;
        }
    }

    // cerr << primes.size() << endl;

    int T; cin >> T;
    while(T--) solve();
}
