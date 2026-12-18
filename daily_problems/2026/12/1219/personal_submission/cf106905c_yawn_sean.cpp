#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int t, mod = 998244353;
	cin >> t;

	while (t --) {
		int n, k;
		cin >> n >> k;
		
		vector<int> p(n);
		for (auto &x: p) cin >> x, x --;

		vector<int> pos(n);
		for (int i = 0; i < n; i ++) pos[p[i]] = i;

		auto f = [&] (int k) -> int {
			int ans = 0;
			vector<int> to_use(n, 1);

			for (int i = 0; i < n; i ++) {
				int v1 = 1, v2 = 1;
				vector<int> vals;
				for (int i = 0; i < n; i ++) {
					if (to_use[i]) {
						vals.emplace_back(i);
					}
				}

				for (int j = 0; j < n - i; j ++) {
					int c = max(0, min(vals[j] + k, n - 1) - i + 1 - j);
					v1 = 1ll * v1 * c % mod;
					
					if (vals[j] < p[i]) c = max(c - 1, 0);
					v2 = 1ll * v2 * c % mod;
				}

				ans = (ans + v1) % mod;
				ans = (ans + mod - v2) % mod;

				if (pos[p[i]] > p[i] + k) break;
				to_use[p[i]] = 0;
			}

			return ans;
		};

		cout << (f(k) + mod - f(k - 1)) % mod << '\n';
	}

	return 0;
}