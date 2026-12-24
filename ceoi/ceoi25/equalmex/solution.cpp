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

struct Mex {
    struct node {
        int l=0, r=0;
        int x=1e9;
    };

    vec<node> t;
    vec<int> ts;
    int N;

    Mex() {
        t.reserve(2e7);
        t.resize(1);
    }

    int clone(int v) {
        t.emplace_back(t[v]);
        assert(t.size() < t.capacity() -2);
        return t.size()-1;
    }
    void pull(int v) {
        t[v].x = max(t[t[v].l].x, t[t[v].r].x);
    }
    void add(int *v, int l, int r, int &q, int &x) {
        *v = clone(*v);
        if(r-l == 1) {
            t[*v].x = x;
            return;
        }
        int m = (l+r)/2;
        if(q < m) add(&t[*v].l, l, m, q, x);
        else      add(&t[*v].r, m, r, q, x);
        pull(*v);
    }
    int query(int v, int l, int r, int x) {
        if(r-l == 1) return l;
        int m = (l+r)/2;
        if(t[t[v].l].x < x) return query(t[v].r, m, r, x);
        else return query(t[v].l, l, m, x);
    }

    void build(vec<int> &V) {
        N = V.size();
        ts.resize(N+1);

        for(int i=N-1; i>=0; i--) {
            ts[i] = ts[i+1];
            add(&ts[i], 0, 4e5+3, V[i], i);
        }
    }

    int operator()(int ql, int qr) {
        int k = query(ts[ql], 0, 4e5+3, qr);
        // infof("mex of [{}, {}) = {}", ql, qr, k);
        return k;
    }
};

constexpr int LOG = 21;

vector<int> solve(int n, vector<int>& V, int q, vector<pair<int,int>>& queries) {
    int &N = n;
    Mex mex;
    for(auto &v: V) v--;
    mex.build(V);

    vec<vec<int>> Ipos(N+1);

    for(int i=0; i<N; i++) {
        if(V[i] <= N) Ipos[V[i]].push_back(i);
    }
    for(int i=0; i<=N; i++) Ipos[i].push_back(N);

    vec<int> ans(q);
    vec<vec<array<int, 3>>> opt(N+1);
    int T=0;

    for(int i=N-1; i>=0; i--) {
        int p = i+1;
        int x = V[i]==0 ? 1 : 0;

        opt[x].push_back({i, p, T++});

        if(V[i] >= N) continue;
        int nxt = *upper_bound(all(Ipos[V[i]]), i);

        if(V[i] != 0) {
            auto it = opt[V[i]].end();
            if(it == opt[V[i]].begin()) continue;
            it--;
            p = (*it)[1];
        }
        else {
            p = *lower_bound(all(Ipos[x]), p) +1;
        }

        while(p <= nxt) {
            x = mex(i, p);
            infof("push opt: {}, {}", i, p);
            opt[x].push_back({i, p, T++});
            p = *lower_bound(all(Ipos[x]), p) +1;
        }
    }

    vec<vec<pii>> tb(LOG, vec<pii>(T+1));
    for(int i=0; i<LOG; i++) tb[i][T].fi = N+1, tb[i][T].se = T;

    for(int x=0; x<=N; x++) {
        reverse(all(opt[x]));

        for(int i=opt[x].size()-1; i>=0; i--) {
            auto &[l, r, t] = opt[x][i];
            auto it = lower_bound(all(opt[x]), (array<int, 3>){r, -1, -1});
            tb[0][t].fi = r;
            tb[0][t].se = it==opt[x].end()? T : (*it)[2];

            for(int p=1; p<LOG; p++) {
                tb[p][t].fi = tb[p-1][tb[p-1][t].se].fi;
                tb[p][t].se = tb[p-1][tb[p-1][t].se].se;
            }
        }
    }

    for(int i=0; i<q; i++) {
        auto &[l, r] = queries[i];
        ++r;

        int x = mex(l, r);

        auto it = lower_bound(all(opt[x]), (array<int, 3>){l, -1, -1});
        int t = (*it)[2];

        for(int p=LOG-1; p>=0; p--) {
            if(tb[p][t].fi > r) continue;
            ans[i] += 1 << p;
            l = tb[p][t].fi;
            t = tb[p][t].se;
            if(t == -1) break;
        }
    }

    return ans;
}

#ifdef LOCAL
int main()
{
	std::ios_base::sync_with_stdio(false);
	std::cin.tie(0);
	int n,q;
	std::cin>>n>>q;
	std::vector<int> vec;
	for(int i=0;i<n;i++)
	{
		int x;
		std::cin>>x;
		vec.push_back(x);
	}
	std::vector<std::pair<int,int>> queries;
	for(int i=0;i<q;i++)
	{
		int l,r;
		std::cin>>l>>r;
		queries.push_back(std::make_pair(l,r));
	}
	std::vector<int> res=solve(n,vec,q,queries);
	for(int i=0;i<q;i++)
		std::cout<<res[i]<<'\n';
	return 0;
}
#endif
