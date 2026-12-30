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

		vector<vector<int>> path(n);
		for (int i = 0; i < n - 1; i ++) {
			int u, v;
			cin >> u >> v;
			u --, v --;
			path[u].emplace_back(v);
			path[v].emplace_back(u);
		}

		vector<int> dis(n, -1), que;

		for (int i = 0; i < n; i ++) {
			for (auto &j: path[i]) {
				if (nums[i] != nums[j]) {
					dis[i] = 1;
					que.emplace_back(i);
					break;
				}
			}
		}

		for (int i = 0; i < que.size(); i ++) {
			auto u = que[i];
			for (auto &v: path[u]) {
				if (dis[v] == -1) {
					dis[v] = dis[u] + 1;
					que.emplace_back(v);
				}
			}
		}

		for (auto &x: dis) cout << x << ' '; cout << '\n';
	}

    return 0;
}