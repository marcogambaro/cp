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

int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int N; cin >> N;

    vec<pii> V(N);
    for(auto &[x, y]: V) {
        cin >> x >> y;
    }

    int f;
    for(f = 0; f < N; ++f) {
        if(V[f].se == 0) break;
    }

    vec<int> A = {-1};
    for(int i = (f + 2) % N; i != f; i = (i + 2) % N) {
        A.emplace_back(V[i].se);
    }

    A.emplace_back(-1);

    int cnt = 0;
    for(int i = 1; i + 1 < A.size(); ++i) {
        cnt += (A[i] > A[i - 1]) && (A[i] > A[i + 1]);
    }

    cout << cnt << lf;
}
