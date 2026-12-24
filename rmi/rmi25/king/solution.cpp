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

constexpr int mod = 998244353;

int add(ll a, ll b) {
    return (a+b+mod)%mod;
}

int mul(ll a, ll b) {
    return a*b%mod;
}

int fe(ll b, int e) {
    ll ans = 1;
    while(e) {
        if(e&1) ans = mul(ans, b);
        b = mul(b, b);
        e >>= 1;
    }
    return ans;
}

vec<int> fc, ifc;

int choose(int n, int k) {
    if(k > n || k < 0) return 0;
    return mul(fc[n], mul(ifc[k], ifc[n-k]));
}

void prec(int subtask_id) {
    fc.resize(10000);
    fc[0] = 1;
    for(int i=1; i<fc.size(); i++) {
        fc[i] = mul(i, fc[i-1]);
    }

    ifc.resize(fc.size());
    ifc.back() = fe(fc.back(), mod-2);
    for(int i=fc.size()-2; i>=0; i--) {
        ifc[i] = mul(i+1, ifc[i+1]);
    }
}

int frac(ll a, ll b) {
    return mul(a, fe(b, mod-2));
}

int solve(int N, int K) {
    if(K == 0) return 0;

    int ans = 0;

    ans = add(ans, 1); // bottom start
    ans = add(ans, frac(2*N-1 - K+1, 2*N-1)); // top start

    // top
    //ll e = frac(choose(2*N-3, K-1), fe(choose(2*N-1, K-1));
    ll e = frac(mul(2*N-1-K+1, 2*N-2-K+1) ,mul(2*N-1, 2*N-2));
    ans = add(ans, mul(N-1, e));

    // bottom
    // ll b = frac(choose(2*N-4, K-1), choose(2*N-1, K-1));
    ll b = frac(mul(2*N-1-K+1, mul(2*N-2-K+1, 2*N-3-K+1)), mul(2*N-1, mul(2*N-2, 2*N-3)));
    if(K-1 > 2*N-4) b = 0;

    // ll a = frac(choose(2*N-4, K-2), choose(2*N-1, K-1));
    ll a = frac( mul(2*N-K, mul(2*N-K-1, K-1)), mul(2*N-1, mul(2*N-2, 2*N-3)));
    if(2*N-4 < K-2 || K-2 < 0) a = 0;
    ll c = a;

    ans = add(ans, mul(N-1, add(a, add(b, c))));

    return mul(ans, frac(K, 2*N));
}

#ifdef LOCAL
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int subtask_id;
    cin >> subtask_id;

    prec(subtask_id);

    int t;
    cin >> t;
    while (t--)
    {
        int n, k;
        cin >> n >> k;
        cout << solve(n, k) << '\n';
    }

    return 0;
}
#endif
