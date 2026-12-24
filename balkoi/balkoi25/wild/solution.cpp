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

#define L(n) treap[n].L
#define R(n) treap[n].R

struct node{
	int L, R;
	int x;
	int prio;
	int sz;
    int mmin, mmax;

	node(int xx, int s=1) {
		sz = s;
		x = mmin = mmax = xx;
        if(s == 0) mmin = INT_MAX, mmax = INT_MIN;
		prio = timmy_loves_gambling();
		L = 0, R = 0;
	}

    node() {}
};

vector<node> treap(1, node(0,0));

int make(int x) {
	treap.push_back(node(x));
	return treap.size()-1;
}

void pull(int n) {
    treap[n].sz = treap[L(n)].sz + treap[R(n)].sz +1;
    int x = treap[n].x;
    treap[n].mmax = max(x, max(treap[L(n)].mmax, treap[R(n)].mmax));
    treap[n].mmin = min(x, min(treap[L(n)].mmin, treap[R(n)].mmin));
}

array<int, 2> split(int n, int k) {
    if(n == 0) return {0, 0};

    if(treap[L(n)].sz <= k) {
        auto[l, r] = split(R(n), k - treap[L(n)].sz -1);
        treap[n].R = l;
        pull(n);
        return {n, r};
    }
    else {
        auto[l, r] = split(L(n), k);
        treap[n].L = r;
        pull(n);
        return {l, n};
    }
}

int merge(int l, int r) {
    if(l == 0 || r == 0) return l^r;

    if(treap[l].prio >= treap[r].prio) {
        treap[l].R = merge(treap[l].R, r);
        pull(l);
        return l;
    }
    else {
        treap[r].L = merge(l, treap[r].L);
        pull(r);
        return r;
    }
}

int merge(vector<int> v) {
    for(int i=1; i<v.size(); i++)
        v[i] = merge(v[i-1], v[i]);
    return v.back();
}

int &find(int n, int k) {
    if(treap[L(n)].sz == k) return treap[n].x;

    if(treap[L(n)].sz < k)  return find(R(n), k-treap[L(n)].sz-1);
    else                    return find(L(n), k);
}

void point_update(int n, int k, int &x) {
    if(treap[L(n)].sz == k) {
        treap[n].x = x;
        pull(n);
        return;
    }

    if(treap[L(n)].sz < k)  point_update(R(n), k-treap[L(n)].sz-1, x);
    else                    point_update(L(n), k, x);
    pull(n);
}

////////////////////////////////////////////////////////////////////////

int N;
set<int> active;        //left point range attivi
set<int> rngs;        //left point di tutti i range
vector<int> t, endr;  //puntatore alla root, massimo, fine range del range che comincia in i
bitset<(int)4e5+5> act;

void init(int N, vector<int> A) {
    treap.reserve(N+5);
    ::N = N;
    t.resize(N);
    endr.resize(N);

    int root = make(A[0]);
    int l = 0, mmax = A[0];

    auto getrange = [&](int i) -> void { //get the range [l, i)
        if(A[i-1] != mmax) active.insert(l), act[l] = 1;
        rngs.insert(l);
        t[l] = root;
        endr[l] = i-1;
    };

    for(int i=1; i<N; i++) {
        if(A[i] <= A[i-1])  root = merge(root, make(A[i]));
        else {
            getrange(i);
            root = make(A[i]);
            l = i;
            mmax = A[i];
        }
    }

    getrange(N);
    return;
}

void activity_check(set<int>::iterator &it) {
    act[*it] = (treap[t[*it]].mmax != treap[t[*it]].mmin);

    if(act[*it]) {
        active.insert(*it);
    }
    else {
        active.erase(*it);
    }
}

void unite_range(set<int>::iterator &it1, set<int>::iterator &it2, bool can_erase_it = 1) {
    t[*it1] = merge(t[*it1], t[*it2]);
    endr[*it1] = endr[*it2];

    if(treap[t[*it1]].mmax == treap[t[*it1]].mmin) {
        act[*it1] = 0;
        if(can_erase_it) active.erase(*it1);
        active.erase(*it2);
        rngs.erase(it2);
    }
    else {
        act[*it1] = 1;
        active.insert(*it1);
        active.erase(*it2);
        rngs.erase(it2);
    }
}

bool split_range(set<int>::iterator &it, int p, bool can_erase_it = 1) { //separa in [*it, p-1] [p, endr[*it]]
    if(treap[t[*it]].sz == p-*it || p <= *it) return 0;

    auto [a, b] = split(t[*it], p-1-*it);
    t[*it] = a;
    t[p] = b;
    act[*it] = (treap[t[*it]].mmax != treap[t[*it]].mmin);
    act[p] = (treap[t[p]].mmax != treap[t[p]].mmin);
    endr[p] = endr[*it];
    endr[*it] = p-1;

    if(act[*it]) active.insert(*it);
    else        active.erase(*it);

    rngs.insert(p);
    if(act[p])  active.insert(p);
    else        active.erase(p);
    return 1;
}


void change(int p, int x) {
    auto it = rngs.upper_bound(p); it--;

    point_update(t[*it], p-*it, x);
    activity_check(it);

    auto it2 = it; it2++;
    if(p == endr[*it] && it2 != rngs.end()) {
        int &sc = treap[t[*it2]].mmax;

        if(x >= sc) { //unisci range
            unite_range(it, it2);
        }
    }
    else if(p != N-1) {
        int &sc = find(t[*it], p+1-*it);

        if(x < sc) { //separa range
            split_range(it, p+1);
        }
    }

    if(p-*it == 0 && it != rngs.begin()) {
        it2 = it; it2--;
        int &pv = treap[t[*it2]].mmin;

        if(x <= pv) { //unisci range
            unite_range(it2, it);
        }
    }
    else if(p != 0) {
        int &pv = find(t[*it], p-1-*it);

        if(x > pv) { //separa range
            split_range(it, p);
        }
    }
}

int fullpert(int n, int sz) {
    auto [res, trash] = split(n, sz-2);
    int x = treap[res].mmax;
    treap[trash].x = treap[trash].mmax = treap[trash].mmin = x;
    return res = merge(trash, res);
};

void perturb(int l, int r) {
    bool a = 0, b = 0;
    auto it = rngs.upper_bound(l); --it;
    a = split_range(it, l);
    auto itl = it;
    it = rngs.upper_bound(r); --it;
    b = split_range(it, r+1);
    auto itr = it;

    for(it = active.lower_bound(l); it != active.end() && endr[*it] <= r; it++) {
        t[*it] = fullpert(t[*it], endr[*it]-*it+1);
        if(endr[*it] == r) b = 0;
    }

    if(b) {
        //try to merge r
        auto rit = itr;
        auto rit2 = rit; rit2++;
        if(rit2 != rngs.end() && treap[t[*rit]].mmin >= treap[t[*rit2]].mmax)
            unite_range(rit, rit2);
    }

    it = active.upper_bound(r);
    while(it != active.begin()) {
        it--;
        if(*it < l) break;

        act[*it] = (treap[t[*it]].mmax != treap[t[*it]].mmin);

        auto rit = rngs.find(*it);
        auto rit2 = rit; rit2++;
        if(rit2 != rngs.end() && treap[t[*rit]].mmin >= treap[t[*rit2]].mmax)
            unite_range(rit, rit2, 0);

        if(!act[*it]) it = active.erase(it);
    }

    if(a) {
        //try to merge l
        auto rit = itl;
        auto rit2 = rit; rit2++;
        if(rit2 != rngs.end() && treap[t[*rit]].mmin >= treap[t[*rit2]].mmax)
            unite_range(rit, rit2);
    }
}

int calc(int p) {
    auto it = rngs.upper_bound(p); it--;
    int root = t[*it];

    return find(root, p-*it);
}

#ifdef LOCAL
signed main() {
    ios::sync_with_stdio(0);
	cin.tie(0);

    int N, Q; cin >> N >> Q;
    vector<int> A(N, 0);
    for (int i = 0; i < N; i++) {
        cin >> A[i];
    }
    init(N, std::move(A));

    vector<int> q;

    for (int i = 0; i < Q; i++) {
        if(DBG) {
            infof("state before query %d", i);
            for(int j=0; j<N; j++)
                info("%d ", calc(j));
            infof("");
        }

        int type; cin >> type;
        if (type == 1) {
            int p, x; cin >> p >> x;
            infof("%d %d %d", type, p, x);
            change(p, x);
        } else if (type == 2) {
            int l, r; cin >> l >> r;
            infof("%d %d %d", type, l, r);
            perturb(l, r);
        } else {
            int p; cin >> p;
            int x = calc(p);
            infof("%d %d", type, p);
            cout << x << "\n";
            q.push_back(x);
            cout.flush();
        }
    }

    for(int i: q) cout << i << "\n";
}
#endif
