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

int DAY = 0;

int read(ll p) {
    DAY++;
    cout << "r " << p << endl;
    cin >> p;
    return p;
}

void write(ll p, int v) {
    DAY++;
    cout << "w " << p _ v << endl;
}

void answer(int x) {
    cout << "! " << x << endl;
    exit(0);
}

struct node {
    int l = 0, r = 0;
    int p = 0;
    int d = 0;
    int jump = 0;
};
vec<node> t;

int make() {
    t.emplace_back();
    return t.size()-1;
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    int N, M; cin >> N >> M;

    t.resize(M+2);

    map<int, vec<pii>> mp, mp2;
    int dmax_tree = 0;

    vec<int> root(7);
    root[6] = M+1;

    for(int i = 0; i < M; i++) {
        mp[0].emplace_back(i+1, 1);
    }

    for(int i = 0; i < 6; i++) {
        for(int d = 0; ; d += 2) {
            vec<pii> v = mp[d];
            mp.erase(d);

            for(int j = 0; j+1 < (int)v.size(); j += 2) {
                int n = make();
                t[n].l = v[j].fi;
                t[n].r = v[j+1].fi;
                t[v[j].fi].p = n;
                t[v[j+1].fi].p = n;
                t[n].d = d+2;
                mp[d+2].emplace_back(n, 0);
            }

            for(int j = 0; j < v.size(); j++) {
                if(!v[j].se) {
                    int n = (i == 5 ? M+1 : make());
                    t[v[j].fi].jump = n;
                    t[n].d = d;
                    mp2[d].emplace_back(n, 1);
                }
            }

            dmax_tree = max(dmax_tree, d);
            if(v.size() == 1) root[i] = v[0].fi;
            if(mp.empty()) break;

            if(v.size()%2 == 1) {
                mp[d+2].push_back(v.back());
            }
        }

        mp.swap(mp2);
    }

    infof("tree finishes in {} days", dmax_tree);

    int v = N+1;
    while(1) {
        if(DAY == t[v].d) {
            write(v, 1);
            if(t[v].p == 0) break;
        }
        else if(DAY == t[t[v].p].d-1) {
            int p = t[v].p;
            int x = read(t[p].l ^ t[p].r ^ v);

            if(x == 1) {
                if(t[p].l == v) break;
                else {
                    v = t[p].jump;
                }
            }
            else v = p;
        }
        else read(0);
    }
    while(DAY <= dmax_tree) read(0);

    int ans = 0;

    for(int i = 0; i < 7; i++) {
        if(read(root[i])) ans += (1 << i);
    }

    answer(ans);
}
