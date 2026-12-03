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

	set<pair<int, int>> tmp;
	for (int i = 0; i < n; i ++) tmp.insert({nums[i], i});

	vector<pair<int, int>> ops;

	for (int i = 0; i < n - 1; i ++) {
		tmp.erase({nums[i], i});

		while (tmp.begin()->first < nums[i]) {
			auto [v, idx] = *tmp.begin();
			tmp.erase({v, idx});

			ops.emplace_back(i, idx);
			int w = nums[i] + nums[idx];
			nums[i] = w / 2;
			nums[idx] = w - w / 2;

			tmp.insert({nums[idx], idx});
		}
	}

	cout << ops.size() << '\n';
	for (auto &[x, y]: ops) cout << x + 1 << ' ' << y + 1 << '\n';

	return 0;
}