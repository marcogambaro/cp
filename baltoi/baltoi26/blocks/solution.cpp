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

constexpr string YES = "YES\n", NO = "NO\n";

void even(int N, int K, vec<int> &f) {
    for(auto &i: f) {
        if(i & 1) {
            cout << NO;
            return;
        }
    }

    vec<int> ans(N);
    int l = 0;

    for(int c=0; c<K; c++) {
        for(int j = 0; j*2 < f[c]; j++) {
            ans[l] = c;
            ans[N-1-l] = c;
            l++;
        }
    }

    cout << YES;
    for(auto &i: ans) cout << i+1 << " "; cout << lf;
    return;
}

void odd(int N, int K, vec<int> &f) {
    vec<int> odd;
    deque<int> ans;

    for(int i=0; i<K; i++) {
        if(f[i]&1) odd.push_back(i);
    }

    sort(all(odd), [&](int i, int j){return f[i] < f[j];});

    if(odd.size() > 1 && f[odd[1]] == 1) {
        cout << NO;
        return;
    }

    swap(odd[0], odd[odd.size()/2]);

    for(int i=0; i<odd.size()-1; i++) {
        ans.push_back(odd[(i + odd.size()/2 + 1)%odd.size()]);
    }

    for(int i=0; i<odd.size(); i++) {
        ans.push_back(odd[i]);
    }

    for(int i=0; i<odd.size()-1; i++) {
        ans.push_back(odd[(odd.size()-1 + (ll)i * (odd.size()/2))%odd.size()]);
    }

    for(int i=0; i<odd.size(); i++) {
        f[odd[i]] -= 3;
    }
    f[odd[odd.size()/2]] += 2;

    for(int i = 0; i < K; i++) {
        while(f[i]) {
            ans.push_back(i);
            ans.push_front(i);
            f[i] -= 2;
        }
    }

    cout << YES;
    for(int &i: ans) cout << i+1 << " "; cout << lf;
}

void solve() {
    int N, K; cin >> N >> K;

    vec<int> f(K);
    for(int i=0; i<N; i++) {
        int x; cin >> x;
        x--;
        f[x]++;
    }

    if(N%2 == 0) even(N, K, f);
    else odd(N, K, f);
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t; cin >> t;
    while(t--) solve();
}
