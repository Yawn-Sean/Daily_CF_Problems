#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	string s;
	cin >> n >> s;

	int l = 0, r = 0, pt = 0;
	vector<int> pos = {pt};

	for (int i = 1; i < n; i ++) {
		if (s[i] == s[i - 1]) pt ^= 1;
		else pt = 2 * pt - (pt ^ 1);
		l = min(l, pt);
		r = max(r, pt);
		pos.emplace_back(pt);
	}

	cout << r - l + 1 << '\n';
	for (int i = l; i <= r; i ++) cout << (char)(s[0] ^ ((i & 2) >> 1)); cout << '\n';
	for (auto &x: pos) cout << x - l + 1 << ' '; cout << '\n';

	return 0;
}