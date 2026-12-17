#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int t, M = 1e6;
	cin >> t;

	long long inf = 1e18;
	cout << fixed << setprecision(10);

	while (t --) {
		int n, m, times;
		cin >> n >> m >> times;

		vector<int> nums(n);
		for (auto &x: nums) cin >> x;

		vector<vector<pair<int, int>>> path(n);

		while (m --) {
			int u, v, w;
			cin >> u >> v >> w;
			u --, v --;
			path[u].emplace_back(v, w);
		}

		vector<long long> dis(n, inf);
		dis[0] = 0;

		priority_queue<pair<long long, int>> pq;
		pq.push({0, 0});

		while (!pq.empty()) {
			auto [d, u] = pq.top(); pq.pop();
			d = -d;

			if (dis[u] == d) {
				for (auto &[v, w]: path[u]) {
					long long nd = d + w;
					if (nd < dis[v]) {
						dis[v] = nd;
						pq.push({-nd, v});
					}
				}
			}
		}

		if (dis[n - 1] == inf) cout << -1 << '\n';
		else {
			vector<int> ord(n);
			iota(ord.begin(), ord.end(), 0);
			sort(ord.begin(), ord.end(), [&] (int i, int j) {
				if (nums[i] != nums[j]) return nums[i] < nums[j];
				return dis[i] < dis[j];
			});

			vector<pair<int, long long>> lines;

			for (auto &i: ord) {
				auto k = nums[i];
				auto b = dis[i];

				while (lines.size() > 1) {
					auto [k1, b1] = lines.end()[-2];
					auto [k2, b2] = lines.end()[-1];

					if ((__int128_t)(b - b1) * (k - k2) >= (__int128_t)(b - b2) * (k - k1)) lines.pop_back();
					else break;
				}

				lines.emplace_back(k, b);
			}

			long double ans = dis[n - 1];

			while (times --) {
				int l = 0, r = lines.size() - 1;

				while (l < r) {
					int mid = (l + r) / 2;
					auto [k1, b1] = lines[mid];
					auto [k2, b2] = lines[mid + 1];

					if (k1 * ans / M + b1 > k2 * ans / M + b2) l = mid + 1;
					else r = mid;
				}

				auto [k, b] = lines[l];
				ans = k * ans / M + b;
			}

			cout << ans << '\n';
		}
	}

	return 0;
}