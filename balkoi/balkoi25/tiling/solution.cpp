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

vec<vec<vec<char>>> ans;

void make(int m) {
	int N = 14;
	vector tb = vector(35, vector<char>(35, '.'));

	for(int tile=0; tile<N/2; tile++) {
		int x = N/2-tile;
		int y = tile;

		tb[x][y] = 'A'+tile;
		for(int i=0; i<N-1; i++) {
			if(m & (1 << i)) x++;
			else    y++;
			tb[x][y] = 'A'+tile;
		}
	}

	ans.emplace_back(tb);

	if(m == 0) return;

	tb = vector(35, vector<char>(35, '.'));
	for(int tile=0; tile<N/2; tile++) {
		int x = 35 - N/2 -1 + tile;
		int y = tile;

		tb[x][y] = 'A'+tile;
		for(int i=0; i<N-1; i++) {
			if(m & (1 << i)) x--;
			else    y++;
			tb[x][y] = 'A'+tile;
		}
	}
	ans.emplace_back(tb);
}

signed main(){	
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);

    ofstream out("output_000.txt");

	for(int m=0; ans.size() < 16000 && m < (1<<13); m++) {
		make(m);
	}

	infof("made %d solutions", ans.size());
	while(ans.size() > 16000) ans.pop_back();
	out << ans.size() << "\n";
	for(auto &a: ans) {
		out << "35 35\n";
		for(auto &b: a) {
			for(auto &c: b) out << c;
			out << "\n";
		}
	}
}
