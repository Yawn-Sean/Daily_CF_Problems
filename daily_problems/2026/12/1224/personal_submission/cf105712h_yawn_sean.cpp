#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;
using ll = long long;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int t, mod = 1e9 + 7;
	cin >> t;

	while (t --) {
		int n; string s;
		cin >> n >> s;

		vector<int> pw2(n + 1, 1);
		for (int i = 1; i <= n; i ++) pw2[i] = 2 * pw2[i - 1] % mod;

		int ans = pw2[n];

		int cl = 0, cr = 0;
		for (int i = 1; i < n; i ++) cr += (s[i] == 'R');

		ans = (ans + mod - pw2[cr]) % mod;

		for (int i = 0; i < n - 1; i ++) {
			if (s[i + 1] == 'R') cr --;
			if (s[i] == 'L') {
				ans = (ans + mod - pw2[cl + cr]) % mod;
				cl ++;
			}
		}

		cout << ans << '\n';
	}

	return 0;
}