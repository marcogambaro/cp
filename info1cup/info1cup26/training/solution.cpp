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

int N, M;
vector<vector<int>> tb, fp;

vector<int> f, c01, c02, c12;
int teams = 0, dteams = 0;

void upd(int t, int v) {
    bool isd = 0;
    if( (c01[t] > 0) + (c02[t] > 0) + (c12[t] > 0) >= 2)
        if( (fp[0][t] + fp[1][t] + fp[2][t])%2 == 1)  isd = 1;

    if(c01[t] && !c02[t] && !c12[t])
        if( (fp[0][t]+fp[1][t]) %2 == 1) isd = 1;

    if(!c01[t] && c02[t] && !c12[t])
        if( (fp[0][t]+fp[2][t]) %2 == 1) isd = 1;

    if(!c01[t] && !c02[t] && c12[t])
        if( (fp[1][t]+fp[2][t]) %2 == 1) isd = 1;

    if(!c01[t] && !c02[t] && fp[0][t]%2==1) isd = 1;
    if(!c01[t] && !c12[t] && fp[1][t]%2==1) isd = 1;
    if(!c02[t] && !c12[t] && fp[2][t]%2==1) isd = 1;

    if(isd) dteams += v;
    if(f[t] != 0) teams += v;
}


signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    cin >> N >> M;
    int nn = N;
    N = 3;
    tb = vector(N, vector<int>(M, -1));
    fp = vector(N, vector<int>(N*M));
    f = c01 = c02 = c12 = vector<int>(M*N);

    auto adj = [&](int i, int j, int v) -> void {
        if(i == 0) {
            if(tb[i][j] == tb[1][j]) c01[tb[i][j]]+=v;
            if(tb[i][j] == tb[2][j]) c02[tb[i][j]]+=v;
        }
        else if(i == 1) {
            if(tb[i][j] == tb[0][j]) c01[tb[i][j]]+=v;
            if(tb[i][j] == tb[2][j]) c12[tb[i][j]]+=v;
        }
        else if(i == 2) {
            if(tb[i][j] == tb[0][j]) c02[tb[i][j]]+=v;
            if(tb[i][j] == tb[1][j]) c12[tb[i][j]]+=v;
        }
        fp[i][tb[i][j]]+=v;
        f[tb[i][j]]+=v;
    };

    for(int i=0; i<nn; i++)
        for(int j=0; j<M; j++) {
            cin >> tb[i][j];
            tb[i][j]--;

            upd(tb[i][j], -1);
            adj(i, j, 1);
            upd(tb[i][j], 1);

        }
    cout << teams-dteams << "\n";

    int Q; cin >> Q;
    while(Q--) {
        int x, y, t; cin >> x >> y >> t;
        t--, x--, y--;
        int oldt = tb[x][y];

        upd(t, -1);
        upd(oldt, -1);

        adj(x, y, -1);
        tb[x][y] = t;
        adj(x, y, 1);

        upd(t, 1);
        upd(oldt, 1);

        cout << teams-dteams << "\n";
    }
   return 0;
}
