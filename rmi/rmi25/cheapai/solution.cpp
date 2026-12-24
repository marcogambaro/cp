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

constexpr int LOG = 20;

struct suffix_array {
    vec<vec<int>> cl;
    int N;

    suffix_array(string &S) {
        N = S.size();

        cl = vector(LOG, vec<int>(N));

        vec<int> ord(N), p(N), c(max(N, 26));

        for(int i = 0; i < N; i++) {
            cl[0][i] = S[i] - 'a';
            c[S[i] - 'a']++;
        }

        for(int i = 1; i < c.size(); i++) c[i] += c[i-1];
        for(int i = 0; i < N; i++) p[i] = --c[cl[0][i]];
        for(int i = 0; i < N; i++) ord[p[i]] = i;

        for(int i = 0, pow = 1; pow < N; i++, pow <<= 1) {
            fill(all(c), 0);
            for(int j = 0; j < N; j++) c[cl[i][j]]++;
            for(int j = 1; j < c.size(); j++) c[j] += c[j-1];

            for(int j = N-1; j >= 0; j--) {
                int k = ord[j] - pow;
                if(k < 0) k += N;
                p[k] = --c[cl[i][k]];
            }

            for(int j = 0; j < N; j++) ord[p[j]] = j;

            cl[i+1][ord[0]] = 0;
            for(int j = 1; j < N; j++) {
                cl[i+1][ord[j]] = cl[i+1][ord[j-1]] + 1;

                if(cl[i][ord[j]] == cl[i][ord[j-1]])
                    if(cl[i][(ord[j] + pow)%N] == cl[i][(ord[j-1] + pow)%N])
                        cl[i+1][ord[j]]--;
            }
        }
    }

    int get(int k) {
        int s = 31 - __builtin_clz(k);

        map<pii, pii> mp;
        int ans = 0;

        for(int i=k-1; i<N; i++) {
            pii a = {cl[s][i-k+1], cl[s][i+1 - (1 << s)]};
            if(mp[a].fi <= i-k+1) {
                mp[a].fi = i+1;
                ans = max(ans, ++mp[a].se);
            }
        }

        return ans;
    }
};

int solve(int K, std::string S) {
    int N = S.size();

    suffix_array sfx(S);

    int ans = S.size();

    auto datazione = [&](int l, int r, int ql, int qr, auto &&rec) -> void {
        if(r == l) return;
        int k = (l+r)/2;

        if(N - (ll)(r-2)*ql >= ans) return;

        if(ql == qr) {
            ans = min(ans, N - (r-2)*ql);
            return;
        }

        int bm = sfx.get(k);

        ans = min(ans, N - (k-1)*bm);

        rec(l, k, ql, bm, rec);
        rec(k+1, r, bm, qr, rec);
    };

    datazione(2, K+1, 1e9, 0, datazione);

    return ans;
}

#ifdef LOCAL
int main() {
	int K;
    string S;

    std::cin >> K >> S;

	std::cout << solve(K, S) << '\n';

	return 0;
}
#endif
