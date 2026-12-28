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

void solve(void) {
    int K; cin >> K;
    int N = 1 << K;

    vec<int> A(N);
    for(auto &x: A) {
        cin >> x;
        x -= 1;
    }

    vec<int> B;
    B.reserve(N);

    for(int k = 1; k < K; ++k) {
        N = A.size();
        for(int i = 0; i < N; i += 2) {
            if(A[i + 1] != (A[i] ^ 1)) {
                cout << "NO" << lf;
                return;
            }

            B.emplace_back(A[i]/2);
        }

        swap(A, B);
        B.clear();
    }

    cout << "YES" << lf;
}

int main(void) {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int T; cin >> T;
    while(T--) solve();
}
