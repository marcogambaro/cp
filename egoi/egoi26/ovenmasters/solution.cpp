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

void die() {
    cout << "NO\n";
    exit(0);
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    int N, M; cin >> N >> M;

    vec<int> ans;
    map<int, queue<int>> mp;
    set<int> top;
    vec<bool> sad(N, 1);

    for(int i = 0; i < M; i++) {
        int k; cin >> k;
        int t; cin >> t;
        int last = t;
        ans.push_back(t);
        sad[t] = 0;

        for(int j=1; j<k; j++) {
            int x; cin >> x;
            if(x < last) die();
            mp[t].push(x);
            last = x;
            sad[x] = 0;
        }
    }

    for(int i = 0; i < N; i++) {
        if(sad[i]) mp[-1].push(i);
    }

    auto solve = [&](map<int, queue<int>>::iterator it, auto &&self) -> void {
        if(it == mp.end()) {
            // the moment of the thruth!!
            if(ans.size() != N) die();
            cout << "YES\n";
            for(auto &i: ans) cout << i << " ";
            cout << lf;
            exit(0);
        }

        auto &[t, q] = *it;
        if(q.empty()) {
            it++;
            self(it, self);
            return;
        }

        // attempt to push next element
        auto itq = mp.lower_bound(q.front());
        itq--;

        if(it == itq) {
            // push attempt succesful
            int x = q.front();
            q.pop();
            ans.push_back(x);
            mp[x].swap(q);
            auto itx = mp.find(x);
            it = mp.erase(it);

            // retry with the smaller top
            if(it != mp.begin()) {
                it--;
                self(it, self);
            }

            // continue with that one
            self(itx, self);
        }
        else {
            // skillissue. try the next one.
            it++;
            self(it, self);
        }
    };

    solve(mp.begin(), solve);
}
