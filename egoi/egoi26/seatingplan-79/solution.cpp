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

int read_int_safely() {
    int tmp;
    cin >> tmp;
    if (!cin) exit(0);
    return tmp;
}

map<array<int, 3>, int> Qmp;

int query(int I, int J, int K) {
    if(J > K) swap(J, K);
    if(I > J) swap(I, J);
    if(J > K) swap(J, K);
    if(I == J || I == K || J == K) exit(1);

    if(Qmp.count({I, J, K})) {
        return Qmp[{I, J, K}];
    }

    cout << "? " << I << ' ' << J << ' ' << K << endl;
    return Qmp[{I, J, K}] = read_int_safely();
}

void answer(const vector<int> &g) {
    cout << "!";
    for (int x : g) {
        cout << ' ' << x;
    }
    cout << endl;
}

vec<int> ans;

void solve() {
    int N = read_int_safely();
    ans = vec<int>(N, -1);
    Qmp.clear();

    vec<vec<int>> dist(N+1);

    int A, B, C;
    int mind = 1e9;
    set<array<int, 3>> tri = {

    };

    vec<int> P = {0, 1, 2, 3, 4};
    while(next_permutation(all(P))) {
        tri.insert({P[0], P[1], P[2]});
    }


    for(auto &[a, b, c]: tri) {
        if(query(a, b, c) < mind) {
            A = a, B = b, C = c;
            mind = query(a, b, c);
        }
    }
    infof("A = %d, B = %d, C = %d", A, B, C);

    mind = 1e9;
    for(int i = 0; i < N; i++) {
        if(i == A || i == B) continue;
        dist[query(A, B, i)].push_back(i);
        mind = min(mind, query(A, B, i));
    }
    dist[mind].push_back(A);
    dist[mind].push_back(B);

    for(int d = 0; d <= N; d++) {
        infof("=======\nchecking d = %d", d);
        for(auto &i: dist[d]) infor("%d ", i); infof("");
    }

    int MD;
    for(int i = N; i >= 0; i--) {
        if(dist[i].empty()) continue;
        MD = i;
        break;
    }

    int l = 0, r = N-1;

    int d = MD;
    int pv = -1, pv2 = -1;

    ans[l++] = dist[d][0];
    if(dist[d].size() > 1) ans[r--] = dist[d][1];
    pv = dist[d][0];
    d--;

    if(dist[d].size() == 1) {
        ans[l++] = dist[d][0];
    }
    else {
        int k = query(A, pv, dist[d][0]);
        if(k >= N-1) { // OCHO!
            swap(dist[d][0], dist[d][1]);
        }

        ans[l++] = dist[d][0];
        ans[r--] = dist[d][1];
    }

    pv2 = pv;
    pv = dist[d][0];
    d--;

    for(; ; d--) {
        infof("=======\niterating d = %d", d);
        for(auto &i: dist[d]) infor("%d ", i); infof("");

        if(dist[d].size() == 1) {
            ans[l++] = dist[d][0];
        }
        else if(dist[d].size() == 2) {
            if(query(pv2, pv, dist[d][0]) != 3)
                reverse(all(dist[d]));
            ans[l++] = dist[d][0];
            ans[r--] = dist[d][1];
        }
        else {
            for(auto &i: dist[d]) {
                ans[l + query(pv2, pv, i) - 3] = i;
            }
            break;
        }

        pv2 = pv;
        pv = dist[d][0];
    }

    answer(ans);
}

signed main() {
    int T = read_int_safely();
    for (int t = 0; t < T; ++t) {
        solve();
    }
    return 0;
}