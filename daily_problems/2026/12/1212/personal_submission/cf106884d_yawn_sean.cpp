#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	while (t --) {
		int n, k;
		cin >> n >> k;

		vector<int> nums(n);
		for (auto &x: nums) cin >> x;
		sort(nums.begin(), nums.end());

		vector<int> dp(k + 1, 0);
		dp[1] = 1;

		int v = 1, c = 0;

		auto solve = [&] () -> void {
			if (v == 1) return ;

			for (int i = k / v; i >= 1; i --) {
				int j = i * v, cur = j;

				for (int w = 0; w < c; w ++) {
					if (cur % v) break;
					cur /= v;
					if (dp[cur]) {
						dp[j] = 1;
						break;
					}
				}
			}
		};

		for (auto &x: nums) {
			if (x == v) c ++;
			else solve(), v = x, c = 1;
		}

		solve();

		for (int i = k; i >= 1; i --) {
			if (dp[i]) {
				cout << i << '\n';
				break;
			}
		}
	}

	return 0;
}