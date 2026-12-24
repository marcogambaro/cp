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

constexpr int mod = 998244353;

ll add(ll a, ll b) {
    return (a+b+mod)%mod;
}

ll mul(ll a, ll b) {
    return a*b%mod;
}

void chadd(ll &a, ll b) {
    a = add(a, b);
}

vec<vec<int>> G;
vec<vec<ll>> d0v, d1v, d2v;

void dfs(int v, int f) {
    vec<ll> &v0 = d0v[v];
    vec<ll> &v1 = d1v[v];
    vec<ll> &v2 = d2v[v];
    v0.resize(2);
    v1.resize(2);
    v2.resize(2);

    v0[0] = 1;
    v2[1] = 1;

    for(int u: G[v]) {
        if(u == f) continue;

        dfs(u, v);

        vec<ll> &u0 = d0v[u];
        vec<ll> &u1 = d1v[u];
        vec<ll> &u2 = d2v[u];

        vec<ll> n0, n1, n2;
        n0.resize(v0.size() + u0.size() - 1);
        n1.resize(v0.size() + u0.size() - 1);
        n2.resize(v0.size() + u0.size() - 1);

        for(int i=0; i<v0.size(); i++) {
            for(int j=0; j<u0.size(); j++) {
                chadd(n2[i+j], mul(v2[i], u2[j]));
                chadd(n2[i+j], mul(v2[i], u1[j]));
                chadd(n1[i+j], mul(v2[i], u0[j]));

                chadd(n1[i+j], mul(v1[i], u2[j]));
                chadd(n1[i+j], mul(v1[i], u1[j]));

                chadd(n1[i+j], mul(v0[i], u2[j]));
                chadd(n0[i+j], mul(v0[i], u1[j]));
            }
        }

        n0.swap(v0);
        n1.swap(v1);
        n2.swap(v2);
    }
}

vector<int> solve(int N, std::vector<int> U, std::vector<int> V) {
    G.resize(N);

    for(int i=0; i<N-1; i++) {
        G[U[i]].push_back(V[i]);
        G[V[i]].push_back(U[i]);
    }

    d0v = d1v = d2v = vec<vec<ll>>(N);
    dfs(0, -1);

    vec<int> ans(N+1);
    for(int i=0; i<=N; i++) {
        ans[i] = add(d1v[0][i], d2v[0][i]);
    }

    if(DBG) {
        for(int i=0; i<N; i++) {
            cout << "----------- i = " << i << endl;
            cout << "db0: " << endl;
            for(auto i: d0v[i]) cout << i << " ";
            cout << endl;
            cout << "db1: " << endl;
            for(auto i: d1v[i]) cout << i << " ";
            cout << endl;
            cout << "db2: " << endl;
            for(auto i: d2v[i]) cout << i << " ";
            cout << endl;
        }
    }

    return ans;
}

#ifdef LOCAL
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(0);

	int N; cin >> N;
	vector<int> U(N - 1);
	vector<int> V(N - 1);

	for (int i = 0; i < U.size(); i++) {
		cin >> U[i] >> V[i];
	}

	vector<int> ans = solve(N, U, V);
	for (auto i : ans) {
		cout << i << " ";
	}
	cout << "\n";
}
#endif
