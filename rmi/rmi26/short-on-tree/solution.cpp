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

vec<int> V;
int N;

struct Glorious {
    set<int> st;  // i > i+1
    set<int> st2; // l of decreasing st intervals
    multiset<int> sans;

    void init() {
        st.insert(N-1);
        st2.insert(N-1);
    }

    void insert1(int i) {
        if(st.count(i)) return;

        auto w = st2.lower_bound(i);
        if(w != st2.end()) {
            auto sw = st.find(*w);
            w++;
            if(w != st2.end())
                if(sw == st.begin() || *prev(sw) < i) {
                    sans.erase(sans.find(*w - (sw == st.begin() ? -1 : *prev(sw))));
                    sans.insert(*w - i);
                }
        }
        st.insert(i);

        auto it = st.find(i);

        if(it != st.begin()) {
            it--;
            if(V[*it] <= V[i]) insert2(i);
            it++;
        }
        else insert2(i);

        it++;
        if(it != st.end()) {
            if(V[i] <= V[*it]) insert2(*it);
            else               erase2(*it);
        }
    }

    void erase1(int i) {
        if(i == N-1) return; // CANNOT BE KILLED
        if(!st.count(i)) return;
        erase2(i);

        st.erase(i);

        auto w = st2.lower_bound(i);
        if(w != st2.end()) {
            auto sw = st.find(*w);
            w++;
            if(w != st2.end())
                if(sw == st.begin() || *prev(sw) < i) {
                    sans.erase(sans.find(*w - i));
                    sans.insert(*w - (sw == st.begin() ? -1 : *prev(sw)));
                }
        }

        auto it = st.lower_bound(i);

        if(it == st.begin() || V[*prev(it)] <= V[*it])
            insert2(*it);

        if(it != st.begin() && V[*prev(it)] > V[*it])
            erase2(*it);
    }

    void insert2(int i) {
        if(st2.count(i)) return;
        sans.erase(sans.find(calc(i)));
        st2.insert(i);
        sans.insert(calc(i));
        sans.insert(calc(i+1));
    }

    void erase2(int i) {
        if(i == N-1) return; // CANNOT BE KILLED
        if(!st2.count(i)) return;
        sans.erase(sans.find(calc(i)));
        sans.erase(sans.find(calc(i+1)));
        st2.erase(i);
        sans.insert(calc(i));
    }

    int calc(int i) {
        auto w = st2.lower_bound(i);
        if(w == st2.begin()) {
            sans.insert(-67);
            return -67;
        }
        auto sw = st.find(*prev(w));
        return *w - (sw == st.begin() ? -1 : *prev(sw));
    }

    int get() {
        sans.insert(-67);
        auto it = sans.end();
        it--;
        if(*it == -67) return N;
        return *it;
    }

    void print_dbg() {
        while(sans.size() && *sans.begin() == -67)
            sans.erase(sans.begin());
        assert((int)sans.size() + 1 == (int)st2.size());
        infof("=================");
        infof("V = {}", V);
        infof("st = {}", st);
        infof("st2 = {}", st2);
        infof("sans = {}", sans);
    }
};

Glorious ds;

int transfer(int pos, int val) {
    if(pos < N-1) ds.erase1(pos);
    if(pos > 0)   ds.erase1(pos-1);

    V[pos] = val;

    if(pos < N-1 && val > V[pos+1]) ds.insert1(pos);
    if(pos > 0 && V[pos-1] > val) ds.insert1(pos-1);

    ds.print_dbg();
    return ds.get();
}

void init(int n, std::vector<int> v) {
    V.resize(n, -1);
    N = n;
    ds.init();

    for(int i=0; i<N; i++) {
        transfer(i, v[i]);
    }
}

#ifdef LOCAL
signed main() {
    int N, Q; cin >> N >> Q;
    vec<int> V(N);
    for(auto &i: V) cin >> i;

    init(N, V);

    while(Q--) {
        int pos, val; cin >> pos >> val;
        cout << transfer(pos, val) << endl;
    }
}
#endif
