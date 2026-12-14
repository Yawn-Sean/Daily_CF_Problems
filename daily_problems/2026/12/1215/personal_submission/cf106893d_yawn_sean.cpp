#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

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

		vector<int> vis(2 * n + 1, -1);
		for (int i = 0; i < n; i ++) vis[nums[i] + n] = i;

		if (vis[n] >= 0) {
			cout << 1 << ' ' << vis[n] + 1 << '\n';
			continue;
		}

		int x = -1;
		for (int i = 1; i <= n; i ++) {
			if (vis[n + i] >= 0 && vis[n - i] >= 0) {
				x = i;
			}
		}

		if (x != -1) {
			cout << 2 << ' ' << vis[n - x] + 1 << ' ' << vis[n + x] + 1 << '\n';
			continue;
		}

		vector<int> vals(n + 1), pos(n + 1);
		for (int i = 0; i < n; i ++) {
			vals[abs(nums[i])] = nums[i];
			pos[abs(nums[i])] = i;
		}

		if (vals[1] < 0) {
			for (auto &x: vals) {
				x = -x;
			}
		}

		x = -1;
		for (int i = 3; i <= n; i ++) {
			if (vals[i] + vals[i - 1] + vals[1] == 0) {
				x = i;
			}
		}

		if (x != -1) {
			cout << 3 << ' ' << pos[1] + 1 << ' ' << pos[x - 1] + 1 << ' ' << pos[x] + 1 << '\n';
			continue;
		}

		int l = -1;
		for (int i = 2; i <= n; i ++) {
			if (vals[i] < 0 && vals[i -1] > 0) {
				l = i;
				break;
			}
		}

		int r = -1;
		for (int i = n - 1; i >= 1; i --) {
			if (vals[i] < 0 && vals[i + 1] > 0) {
				r = i;
				break;
			}
		}

		if (l != -1 && r != -1 && l < r) cout << 4 << ' ' << pos[l - 1] + 1 << ' ' << pos[l] + 1 << ' ' << pos[r] + 1 << ' ' << pos[r + 1] + 1 << '\n';
		else cout << -1 << '\n';
	}

	return 0;
}