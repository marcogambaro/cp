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

int lancia(int x, int y);
int ships, D;

int query(pii X) {
    if(X.fi >= D || X.se >= D) return 1e9;
    int q = lancia(X.fi, X.se);
    if(q == 0) ships--;
    return q;
}

pii solve(pii L, pii R) {
    if(ships == 0) return {1, 1};

    pii M = {L.fi, R.se};
    int q = query(M);

    if(q == 0) return {1, 1};
    if(L.se <= M.se+q || R.fi <= M.fi+q) return {0, 0};

    auto [la, lb] = solve(L, {M.fi+q, M.se+q});
    if(la && lb) return {1, 0};
    if(lb) return solve(L, R);

    auto [ra, rb] = solve({M.fi+q, M.se+q}, R);
    if(ra && rb) return {0, 1};
    if(ra) return solve(L, R);

    pii MM = {M.fi+q, M.se+q};
    query(MM);
    return solve(L, R);
}

void affonda(int N, int M) {
    ships = N;
    D = M;
    solve({0, 1e9}, {1e9, 0});
}

#ifndef EVAL
namespace {
    int N, M;
    vector<pair<int, int>> V;
    int queries = 0;
}

int lancia(int x, int y) {
    queries++;
    cout << queries << "-Lancia in (" << x << ", " << y << "): ";
    if (queries > 100 * N) {
        cout << "Too many queries" << endl;
        exit(0);
    }
    if (x < 0 || x >= M || y < 0 || y >= M) {
        cout << "Invalid query" << endl;
        exit(0);
    }

    if (!V.size()) return -1;

    int res = 1e9;
    for (int i = 0; i < (int)V.size(); i++) {
        res = min(res, max(abs(x - V[i].first), abs(y - V[i].second)));
        if (res == 0) {
            V.erase(V.begin() + i);
            break;
        }
    }
    cout << res << endl;
    return res;
}

int main() {
    int T;

    cin >> T;

    for (int t = 0; t < T; t++) {
        cin >> N >> M;

        queries = 0;
        V.resize(N);

        for (auto &[x, y]: V) cin >> x >> y;

        affonda(N, M);

        if (V.size()) {
            cout << "Not all boats have been sunk" << endl;
            exit(0);
        }
        cout << "Correct. " << queries << " queries." << endl;
    }

    return 0;
}
#endif