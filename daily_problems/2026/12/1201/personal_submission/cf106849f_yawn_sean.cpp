#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;

	vector<int> nums(n);
	for (auto &x: nums) cin >> x;

	vector<vector<int>> pos(n + 1);
	for (int i = 0; i < n; i ++) pos[nums[i]].emplace_back(i);

	int cur = 0;
	for (int i = 1; i < n; i ++) cur += (nums[i] != nums[i - 1]);

	int ans = n;

	for (int i = 0; i <= n; i ++) {
		int w = cur, last = -1;

		for (auto &p: pos[i]) {
			if (p && nums[p] != nums[p - 1]) w --, last = nums[p - 1];
			if (p + 1 < n && nums[p] != nums[p + 1]) {
				w --;
				if (last != -1 && nums[p + 1] != last) w ++;
			}
		}

		ans = min(ans, w);
	}

	cout << ans;

	return 0;
}