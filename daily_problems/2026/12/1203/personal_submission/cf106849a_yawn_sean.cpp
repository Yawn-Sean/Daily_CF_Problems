#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;

	vector<int> nums(n);

	if (n % 4) {
		for (int i = 0; i < n; i ++) {
			nums[i] = (i + 1) / 2 % 2 + 1;
		}
	}
	else {
		for (int i = 0; i < n; i ++) {
			nums[i] = i / 2 % 2 + 1;
		}
	}

	cout << 2 << '\n';
	for (int i = 0; i < n; i ++) cout << nums[i] << " \n"[i == n - 1];
	cout.flush();

	int q;
	cin >> q;

	while (q --) {
		int m;
		cin >> m;

		vector<int> vals(m);
		for (auto &x: vals) cin >> x;

		int cur = 1, mn = 0, mx = 1, dx = 1;

		for (int i = 2; i < m; i ++) {
			if (vals[i] == vals[i - 2]) dx = -dx;
			cur += dx, mn = min(mn, cur), mx = max(mx, cur);
		}

		vector<int> ans;
		int start = -mn;

		vector<pair<int, int>> candidates = {{start, 1}, {n - 1 - start, -1}};
		for (auto &[x, dx]: candidates) {
			vector<int> pos = {x, x + dx};
			int cur = x + dx;

			for (int i = 2; i < m; i ++) {
				if (vals[i] == vals[i - 2]) dx = -dx;
				cur += dx, pos.emplace_back(cur);
			}

			bool flg = true;
			for (int i = 0; i < m; i ++) {
				if (nums[pos[i]] != vals[i]) {
					flg = false;
				}
			}

			if (flg) ans = pos;
		}

		for (int i = 0; i < m; i ++) cout << ans[i] + 1 << " \n"[i == m - 1];
		cout.flush();
	}

	return 0;
}