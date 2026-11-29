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

	vector<vector<int>> path(n);
	for (int i = 0; i < n - 1; i ++) {
		int u, v;
		cin >> u >> v;
		u --, v --;
		path[u].emplace_back(v);
		path[v].emplace_back(u);
	}

	int dis = n;
	long long cnt = 0;

	auto dfs = [&] (auto &self, int u, int p) -> pair<int, int> {
		pair<int, int> ans;
		if (nums[u]) ans = {0, 1};
		else ans = {n, 1};

		for (auto &v: path[u]) {
			if (v != p) {
				auto update = self(self, v, u);
				update.first ++;
				
				int nd = ans.first + update.first;

				if (nd < dis) dis = nd, cnt = 1ll * ans.second * update.second;
				else if (nd == dis) cnt += 1ll * ans.second * update.second;

				if (update.first < ans.first) ans = update;
				else if (update.first == ans.first) ans.second += update.second;
			}
		}

		return ans;
	};

	dfs(dfs, 0, -1);

	cout << dis << ' ' << cnt;

	return 0;
}