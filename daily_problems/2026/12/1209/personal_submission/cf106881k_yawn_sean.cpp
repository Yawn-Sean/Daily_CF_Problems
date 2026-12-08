#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;

	set<int> st = {n + 1};

	for (int i = 1; i <= n; i ++) {
		int x; cin >> x;
		cout << *st.lower_bound(x) - 1 << " \n"[i == n];
		st.insert(x);
	}

	return 0;
}
