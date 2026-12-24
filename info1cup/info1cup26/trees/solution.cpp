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

vector<vector<int>> G;
vector<int> sz;

int calcsz(int v) {
	int k = 1;
	for(int u: G[v])
		k += calcsz(u);
	return sz[v] = k;
}

vector<int> S;

void dfs(int v) {
	sort(all(G[v]), [&](int i, int j){return sz[i] > sz[j];}); //biggest son first

	for(int u: G[v]) {
		dfs(u);
	}

	for(int u: G[v]) if(S.size() && S.back() == u) S.pop_back();
	for(int u: G[v]) if(S.size() && S.back() == u) S.pop_back();

	S.push_back(v);

	cout << S.size() << " ";
	for(int i: S) cout << i << " ";
	cout << "\n";
}

signed main(){	
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

    int N; cin >> N;
	G.resize((1<<N)+1);
	for(int i=2; i<=(1<<N); i++) {
		int p; cin >> p;
		G[p].push_back(i);
	}

	sz.resize((1<<N)+1);
	calcsz(1);

	cout << (1 << N) << "\n";
	dfs(1);
}
