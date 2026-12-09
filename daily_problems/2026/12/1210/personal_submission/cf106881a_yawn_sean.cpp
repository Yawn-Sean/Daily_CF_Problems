#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, m;
	cin >> n >> m;

	vector<int> nums(n);
	for (auto &x: nums) cin >> x;

	for (int i = n - 1; i >= 1; i --) nums[i] -= nums[i - 1];

	for (int i = 0; i < n - 1; i ++) {
		if (2 * nums[i] >= m) {
			return cout << "impossible", 0;
		}
	}

	if (2 * nums.back() > m) return cout << "impossible", 0;

	long long ans = 2 * nums.back();

	for (int i = n - 2; i >= 0; i --) {
		int w = m - 2 * nums[i];
		int total = (ans + w - 1) / w;

		ans = ans + 2ll * total * nums[i];
		if (ans > (int)1e9) return cout << "many", 0;
	}

	cout << ans;

	return 0;
}