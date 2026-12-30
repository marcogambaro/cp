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

void affonda(int N, int M) {
    ships = N;
    D = M;

    set<pii> st;
    map<pii, int> mpl, mpr;

    auto kill = [&](pii p) {
        st.erase(p);
        mpl.erase(p);
        mpr.erase(p);
    };

    while(ships) {
        if(st.empty()) {
            pii p = {0, 0};
            int q = query(p);

            if(q != 0) {
                p.fi += q, p.se += q;
                st.insert(p);
            }
            continue;
        }

        pii p = *st.begin();

        for(pii q: st) {
            if(q.fi+q.se < p.fi+p.se) p = q;
        }

        auto it = st.find(p);

        pii l = (it == st.begin() ? make_pair(0, (int)1e9) : *prev(it));
        pii r = (it == prev(st.end()) ? make_pair((int)1e9, 0) : *next(it));

        if(!mpl[p]) {
            pii m = {l.fi, p.se};
            int q = query(m);

            if(q == 0) {
                kill(l);
                kill(p);
            }
            else if(q >= p.fi-l.fi) mpl[p] = 1;
            else {
                m.fi += q, m.se += q;
                st.insert(m);
            }
        }
        else if(!mpr[p]) {
            pii m = {p.fi, r.se};
            int q = query(m);

            if(q == 0) {
                kill(p);
                kill(r);
            }
            else if(q >= p.se-r.se) mpr[p] = 1;
            else {
                m.fi += q, m.se += q;
                st.insert(m);
            }
        }
        else {
            query(p);
            kill(p);
        }
    }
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
