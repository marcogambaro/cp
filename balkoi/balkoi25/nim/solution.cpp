#include <bits/stdc++.h>
#define ll long long
using namespace std;

long long play(int N, vector<int> A) {
    vector<int> V(34, -1);
    V.swap(A);

    int XOR = 0;
    int ii = 0;
    for(int x: V) {
		XOR ^= x;
		for(int i=0; i<32; i++)
			if(x & (1 << i))	{
				if(A[i] == -1) 	A[i] = ii;
				else			A[i] = -100;
			}
		ii++;
	}

	if(XOR == 0) return 0;
	//cout << (1 << (int)log2(XOR));

	ll ans = 0;
	set<int> st;
	ii = 0;
	for(int x: V) {
		if(x & (1 << (int)log2(XOR)) ) st.insert(ii), ans++;
		ii++;
	}


	for(int p=1, k=0; p<=(1 << (int)log2(XOR)); p*=2, k++)
	{
		if(A[k] == -100) continue;
		else if(A[k] == -1) {
			//JACKPOT!
			ans += (ll)st.size() * p;
		}
		else if(st.count(A[k])) {
			//A[k] è l'unico prescelto
			if(p<(1 << (int)log2(XOR)))	ans += p;
			else 						ans += V[ A[k] ]%(p*2)-p;
		}
	}

	return ans;
}

#ifndef EVAL
int main() {
    int N; cin >> N;

    vector<int> A(N);
    for(int &x: A) cin >> x;

    cout << play(N, A) << endl;
}
#endif