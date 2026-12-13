#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	while (t --) {
		int n;
		cin >> n;

		vector<pair<int, int>> intervals(n);
		for (auto &[l, r]: intervals) cin >> l >> r;

		vector<vector<int>> dp(2 * n + 1, vector<int>(2 * n + 1));

		for (int i = n - 1; i >= 0; i --) {
			auto [vl, vr] = intervals[i];
			for (int l = 0; l <= vl; l ++) {
				for (int r = vr; r <= 2 * n; r ++) {
					for (int sep = vl; sep <= vr; sep ++) {
						int w = 1;
						if (l < sep) w += dp[l][sep - 1];
						if (sep < r) w += dp[sep + 1][r];
						dp[l][r] = max(dp[l][r], w);
					}
				}
			}
		}

		int ans = 0;
		for (auto &x: dp) for (auto &y: x) ans = max(ans, y);

		cout << ans << '\n';
	}

	return 0;
}