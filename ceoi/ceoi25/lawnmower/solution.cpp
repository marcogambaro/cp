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

struct node {
    int l=0, r=0;
    ll x = 0, s = 0;
    ll lzx = 0, lzs = 0;
    ll m = 0;
    int prio = timmy_loves_gambling();
};

vec<node> t(2);
#define L(v) t[t[v].l]
#define R(v) t[t[v].r]

int make_node(ll s) {
    int v = t.size();
    t.emplace_back();
    t[v].s = t[v].m = s;
    return v;
}
void push(int v) {
    L(v).x += t[v].lzx;
    R(v).x += t[v].lzx;
    L(v).s += t[v].lzs;
    R(v).s += t[v].lzs;
    L(v).m += t[v].lzs;
    R(v).m += t[v].lzs;
    L(v).lzx += t[v].lzx;
    R(v).lzx += t[v].lzx;
    L(v).lzs += t[v].lzs;
    R(v).lzs += t[v].lzs;

    t[v].lzx = 0;
    t[v].lzs = 0;
}
void pull(int v) {
    t[v].m = t[v].s;
    if(t[v].l != 0) t[v].m = min(t[v].m, L(v).m);
    if(t[v].r != 0) t[v].m = min(t[v].m, R(v).m);
}

pii split(int v, ll k) {
    if(v == 0) return {0, 0};
    push(v);

    if(t[v].x <= k) {
        auto [l, r] = split(t[v].r, k);
        t[v].r = l;
        pull(v);
        return {v, r};
    }
    else {
        auto [l, r] = split(t[v].l, k);
        t[v].l = r;
        pull(v);
        return {l, v};
    }
}

int merge(int l, int r) {
    if(l==0 || r==0) return l^r;

    if(t[l].prio > t[r].prio) {
        push(l);
        t[l].r = merge(t[l].r, r);
        pull(l);
        return l;
    }
    else {
        push(r);
        t[r].l = merge(l, t[r].l);
        pull(r);
        return r;
    }
}

long long mow(int N, int C, int b, vector<int> &A, vector<int> &V) {
    ll ans = 0;
    int root = 1;

    for(int i=0; i<N; i++) {
        ans += (ll)(V[i] - 1)/C * (ll)(A[i]+b);
        ans += A[i];

        t[root].lzx += (V[i]-1)%C + 1;
        t[root].x += (V[i]-1)%C + 1;

        auto [l, r] = split(root, C);
        t[r].x -= C;
        t[r].s += A[i]+b;
        t[r].m += A[i]+b;
        t[r].lzx -= C;
        t[r].lzs += A[i]+b;

        root = merge(r, l);
        infof("--- i = {}, {}", i, t[root].m + b);
        int v = make_node(t[root].m + b);

        root = merge(v, root);
    }

    auto [v, u] = split(root, 0);
    return ans + t[v].m;
}

#ifdef LOCAL
int main() {
  int n, c, b;
  std::cin >> n >> c >> b;

  std::vector<int> a(n);
  std::vector<int> v(n);

  for (int i = 0; i < n; i++)
    std::cin >> a[i];
  for (int i = 0; i < n; i++)
    std::cin >> v[i];

  std::cout << mow(n, c, b, a, v) << std::endl;

  return 0;
}
#endif
