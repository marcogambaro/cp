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
    int l = 0, m = 0, r = 0;
    int f = 0;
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

    set<int> st2;

    st2.insert(2);
    st2.insert(4);

    for(int i = 0; i < 6; i++) {
        for(int d = 0; !mp.empty(); d++) {
            vec<pii> v = mp[d];
            mp.erase(d);

            if(!st2.count((int)v.size())) {
                for(int j = 0; j+2 < (int)v.size(); j += 3) {
                    int n = make();
                    t[n].f = 3;
                    t[n].l = v[j].fi;
                    t[n].m = v[j+1].fi;
                    t[n].r = v[j+2].fi;
                    t[v[j].fi].p = n;
                    t[v[j+1].fi].p = n;
                    t[v[j+2].fi].p = n;
                    t[v[j].fi].d = d;
                    t[v[j+1].fi].d = d;
                    t[v[j+2].fi].d = d;
                    mp[d+3].emplace_back(n, 0);
                }

                if(v.size()%3 == 2) {
                    int j = v.size()-2;
                    int n = make();
                    t[n].f = 2;
                    t[n].l = v[j].fi;
                    t[n].r = v[j+1].fi;
                    t[v[j].fi].p = n;
                    t[v[j+1].fi].p = n;
                    t[v[j].fi].d = d;
                    t[v[j+1].fi].d = d;
                    mp[d+2].emplace_back(n, 0);
                }
                else if(!mp.empty() && v.size()%3 == 1) {
                    mp[d+1].push_back(v.back());
                }
            }
            else {
                for(int j = 0; j+1 < v.size(); j += 2) {
                    int n = make();
                    t[n].f = 2;
                    t[n].l = v[j].fi;
                    t[n].r = v[j+1].fi;
                    t[v[j].fi].p = n;
                    t[v[j+1].fi].p = n;
                    t[v[j].fi].d = d;
                    t[v[j+1].fi].d = d;
                    mp[d+2].emplace_back(n, 0);
                }

                if(!mp.empty() && v.size()%2 == 1) {
                    mp[d+1].push_back(v.back());
                }
            }

            for(int j = 0; j < v.size(); j++) {
                if(!v[j].se) {
                    int n = (i == 5 ? M+1 : make());
                    t[v[j].fi].jump = n;
                    mp2[d].emplace_back(n, 1);
                }
            }

            dmax_tree = max(dmax_tree, d);
            if(mp.empty() && v.size() == 1) {
                root[i] = v[0].fi;
                t[root[i]].d = d;
                break;
            }
        }

        mp.swap(mp2);
        mp2.clear();
    }

    infof("tree finishes in {} days", dmax_tree);
    t[M+1].d = dmax_tree;

    int v = N+1;
    int x;

    while(1) {
        int p = t[v].p;

        if(DAY == t[v].d) {
            write(v, 1);
            if(p == 0) break;
        }
        else if(t[p].f == 2 && DAY == t[v].d+1) {
            x = read(t[p].l ^ t[p].r ^ v);

            if(x == 1) {
                if(t[p].l == v) break;
                else {
                    v = t[p].jump;
                }
            }
            else v = p;
        }
        else if(t[p].f == 3 && DAY == t[v].d+1) {
            if(v == t[p].l) x = read(t[p].m);
            if(v == t[p].m) x = read(t[p].r);
            if(v == t[p].r) x = read(t[p].l);
        }
        else if(t[p].f == 3 && DAY == t[v].d+2) {
            int xx;
            if(v == t[p].l) xx = read(t[p].r);
            if(v == t[p].m) xx = read(t[p].l);
            if(v == t[p].r) xx = read(t[p].m);

            if(x && xx) {
                if(v == t[p].l)      v = t[p].jump;
                else if(v == t[p].r) v = p;
                else break;
            }
            else if(x) {
                v = t[p].jump;
            }
            else if(!x && !xx) {
                v = p;
            }
            else {
                break;
            }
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
