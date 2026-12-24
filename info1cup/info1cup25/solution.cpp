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
    int K; cin >> K >> K;
    string S; cin >> S;

    reverse(all(S));
    for(int i = 0; ; i++) {
        if(S[i] == '0') S[i] = '9';
        else {
            S[i]--;
            break;
        }
    }

    int c9 = 0;
    for(char i: S) if(i == '9') c9++;

    while(S.size() && S.back() == '0') S.pop_back();
    if(S.empty()) {
        if(K == -1) cout << 10 << lf;
        else        cout << 1 << lf;
        return;
    }

    int X = -1;
    int fa = max(0, c9 - K);

    int l9 = -1;
    int r9 = -1;

    int l0 = -1;

    vec<int> vl9(S.size()), vr9(S.size());

    for(int i = 0; i < (int)S.size() - 1; i++) {
        if(S[i] == '9') {
            if(r9 != i) l9 = i;
            r9 = i+1;
        } else {
            c9++;
        }

        if(S[i] != '0') l0 = i;
        vl9[i] = l9;
        vr9[i] = r9;

        if(S[i+1] == '0') continue;

        int fb = max(0, c9 - K - (S[i+1] == '9'));

        int beat = -1;

        if(fb <= fa)            beat = 0;
        else if(l0 > fb-1)      beat = 0;
        else if(l0 < fb-1)      beat = 1;

        else if(S[l0] == '9' && vr9[l0] - max(vl9[l0], X) >= fb-fa)
            beat = 0;
        else      beat = 1;

        if(beat) {
            X = i;
            fa = fb;
        }
    }

    if(X > -1) S[X+1] -= 1;
    for(int i = 0; i <= X; i++) S[i] = '9';

    while(S.size() < fa) S.push_back('0');
    S.push_back('0');
    for(int i = fa; ; i++) {
        if(S[i] == '9') S[i] = '0';
        else {
            S[i]++;
            break;
        }
    }

    while(S.back() == '0') S.pop_back();
    reverse(all(S));

    cout << S << lf;
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int T; cin >> T;
    while(T--) solve();
}