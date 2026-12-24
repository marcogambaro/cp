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

#define int long long

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

    int N, d, T; cin >> N >> d >> T;
	vector<int> V(N);
	readv(V);

    stack<int> rebels, mt;
	vector<int> pw(N+1);
	pw[N] = -1;

	int reb = N;

	for(int i=0; i<N; i++) {
		rebels.push(i);
		mt.push(i);

		while(!rebels.empty() && i - rebels.top() + V[rebels.top()] > T) {
			rebels.pop();
			int p = mt.top();
			mt.pop();

			if(!mt.empty() && pw[mt.top()] < pw[p]){
				mt.pop();
				mt.push(p);
			}
		}
		if(rebels.empty()) {
			reb--;
			continue;
		}

		pw[mt.top()]++;
	}

	infon("pw ...");
	for(int i: pw) info("%d ", i); infon("");
	infon("reb = %d", reb);

	sort(rall(pw));
	for(int i=0; i<d; i++) reb -= max((ll)0, pw[i]-1);

	cout << reb << "\n";
}
