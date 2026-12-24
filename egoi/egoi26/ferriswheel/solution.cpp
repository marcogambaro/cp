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

    int N; cin >> N;
    string S; cin >> S;

    if(S[0] == '-' || S.back() == '+') cout << "NO\n";
    else {
        cout << "YES\n";
        for(int i = 0; i < N; i++) {
            if(S[i] == '+') cout << i << " ";
        }

        for(int i = N-1; i >= 0; i--) {
            if(S[i] == '-') cout << i << " ";
        }
        cout << lf;
    }
}