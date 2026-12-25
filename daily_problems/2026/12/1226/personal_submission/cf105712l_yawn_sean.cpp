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
		int n, m, k;
		cin >> n >> m >> k;

		int ans = 0;

		if (n >= 2 * k) {
			ans += 1ll * (n - 2 * k + 1) * (n - 2 * k + 2) % mod * (m - k + 1) % mod * (m - k + 1) % mod;
			ans %= mod;
		}

		if (m >= 2 * k) {
			ans += 1ll * (m - 2 * k + 1) * (m - 2 * k + 2) % mod * (n - k + 1) % mod * (n - k + 1) % mod;
			ans %= mod;
		}

		if (n >= 2 * k && m >= 2 * k) {
			ans += mod - 1ll * (n - 2 * k + 1) * (n - 2 * k + 2) % mod * (m - 2 * k + 1) % mod * (m - 2 * k + 2) % mod;
			ans %= mod;
		}

		cout << ans << '\n';
	}

	return 0;
}