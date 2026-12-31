#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;
using ll = long long;
using ld = long double;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	while (t --) {
		int n;
		cin >> n;

		vector<int> nums(n);
		for (auto &x: nums) cin >> x;

		vector<ll> acc(n + 1);
		for (int i = 0; i < n; i ++) acc[i + 1] = acc[i] + nums[i];

		vector<vector<ll>> dp(n, vector<ll>(n, 0));

		for (int l = n - 1; l >= 0; l --) {
			for (int r = l + 1; r < n; r ++) {
				dp[l][r] = max(dp[l][r - 1] + abs(acc[r] - acc[l] - nums[r]), dp[l + 1][r] + abs(acc[r + 1] - acc[l + 1] - nums[l]));
			}
		}

		cout << dp[0][n - 1] << '\n';
	}

    return 0;
}