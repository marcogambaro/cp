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

vec<ll> P, X;
vec<vec<int>> G;
vec<priority_queue<pll>> pq;
ll s;
int N;

void dfs(int v) {
	int bigc = -1;
	for(auto &u: G[v]) {
		dfs(u);
		if(pq[u].size() == 0) continue;
		if(bigc == -1 || pq[u].size() > pq[bigc].size()) bigc = u;
	}

	if(bigc == -1) {
		if(X[v] <= 0) return;
		pq[v].emplace(0, X[v]);
		return;
	}

	pq[v].swap(pq[bigc]);
	for(auto &u: G[v]) {
		if(u == bigc) continue;
		while(!pq[u].empty()) {
			pq[v].emplace(pq[u].top());
			pq[u].pop();
		}
	}

	ll x = X[v];
	ll need = max(0LL, -X[v]);

	while(!pq[v].empty()) {
		auto [nd, g] = pq[v].top();
		nd *= -1;

		if(x >= 0) {
			if(nd > x && nd > need) break;
			pq[v].pop();
			x += g;
		}
		else {
			need = max(need, nd - x);
			pq[v].pop();
			x += g;
		}
	}

	if(x <= 0) return;
	pq[v].emplace(min(0LL, -need), x);

	#ifdef LOCAL
	priority_queue<pll> pq2 = pq[v];
	infof("- pq contents for %d:", v);
	while(!pq2.empty()) {
		auto [a, b] = pq2.top();
		pq2.pop();
		infof("[%lld %lld]", -a, b);
	}
	#endif
}

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);

	cin >> N;
	P = X = vec<ll>(N+1);
	G.resize(N+1);
	pq.resize(N+1);
	cin >> X[0];
	for(int i=1; i<N+1; i++) {
		cin >> X[i] >> P[i];
	}

	for(int i=1; i<=N; i++) {
		G[P[i]].push_back(i);
	}

	dfs(0);
	cout << pq[0].top().se-X[0] << "\n";

	#ifdef LOCAL
	infof("- pq final contents:");
	while(!pq[0].empty()) {
		auto [a, b] = pq[0].top();
		pq[0].pop();
		infof("[%lld %lld]", -a, b);
	}
	#endif
}
