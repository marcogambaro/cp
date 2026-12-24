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

constexpr int Z = 2;
vec<int> mds = {998244353, 998244853};

struct qua {
    vec<int> v;

    qua() {
        v.resize(Z, 0);
    }
};

bool operator==(qua &a, qua &b) {
    for(int i=0; i<Z; i++) {
        if(a.v[i] != b.v[i]) return 0;
    }
    return 1;
}

qua operator+(qua &a, qua &b) {
    qua q;
    for(int i=0; i<Z; i++) {
        q.v[i] = (a.v[i] + b.v[i])%mds[i];
    }
    return q;
}

qua operator*(qua &a, ll b) {
    qua q;
    for(int i=0; i<Z; i++) {
        q.v[i] = a.v[i]*b%mds[i];
    }
    return q;
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int N, M, K; cin >> N >> M >> K;

    vec<string> V(N);
    for(auto &i: V) cin >> i;

    vec<qua> hs(N);
    vec<qua> dp(N);
    qua tot;

    for(int i = 0; i < N; i++) {
        for(int j = 0; j < Z; j++) {
            hs[i].v[j] = abs((int)timmy_loves_gambling())%mds[j];
        }
        dp[i] = hs[i] * K;
        tot = tot + dp[i];
    }

    for(int i = 0; i < M; i++) {
        qua qa, qt, qc, qg;

        for(int j = 0; j < N; j++) {
            if(V[j][i] != 'A') qa = qa+hs[j];
            if(V[j][i] != 'T') qt = qt+hs[j];
            if(V[j][i] != 'C') qc = qc+hs[j];
            if(V[j][i] != 'G') qg = qg+hs[j];
        }

        for(int j = 0; j < N; j++) {
            if(V[j][i] == 'A') dp[j] = dp[j] + qa;
            if(V[j][i] == 'T') dp[j] = dp[j] + qt;
            if(V[j][i] == 'C') dp[j] = dp[j] + qc;
            if(V[j][i] == 'G') dp[j] = dp[j] + qg;
        }
    }

    for(int i = 0; i < N; i++) {
        if(dp[i] == tot) {
            cout << i+1 << lf;
            return 0;
        }
    }
}
