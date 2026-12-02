#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	string s;
	cin >> s;

	int n = s.size();

	int cur = 0;
	for (auto &c: s) cur += (c & 1);

	int mn = n, mx = 0;

	for (int i = 0; i < n; i ++) {
		if (s[i] & 1) cur --;
		else cur ++;
		int v = (i % 2 ? cur : n - cur);
		mn = min(mn, v);
		mx = max(mx, v);
	}

	cout << mn << ' ' << mx;

	return 0;
}