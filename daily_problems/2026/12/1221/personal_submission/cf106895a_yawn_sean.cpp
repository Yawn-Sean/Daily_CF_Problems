#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;
using ll = long long;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	while (t --) {
		string s; cin >> s;

		int cur = 0;
		for (auto &c: s) cur += c - '0';

		cout << (cur % 3 || (s.back() - '0') % 2 ? "NO" : "YES") << '\n';
	}

	return 0;
}