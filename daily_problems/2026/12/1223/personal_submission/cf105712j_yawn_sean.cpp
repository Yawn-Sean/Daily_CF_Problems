#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;
using ll = long long;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	while (t --) {
		int n, m;
		cin >> n >> m;

		vector<vector<int>> path(n);
		while (m --) {
			int u, v;
			cin >> u >> v;
			u --, v --;
			path[u].emplace_back(v);
		}

		int u = -1, v = -1;

		for (int i = 0; i < n; i ++) {
			vector<int> vis(n, 0);
			for (auto &j: path[i]) vis[j] = 1;
			for (int j = i + 1; j < n; j ++) {
				if (!vis[j]) {
					u = i;
					v = j;
					break;
				}
			}
			if (u != -1) break;
		}

		if (u == -1) cout << "No\n";
		else {
			cout << "Yes\n";
			vector<int> ans(n); int pt = 3;
			for (int i = 0; i < n; i ++) {
				if (i != u && i != v) {
					ans[i] = pt ++;
				}
			}

			ans[u] = 1, ans[v] = 2;
			for (int i = 0; i < n; i ++) cout << ans[i] << " \n"[i == n - 1];
			ans[v] = 1, ans[u] = 2;
			for (int i = 0; i < n; i ++) cout << ans[i] << " \n"[i == n - 1];
		}
	}

	return 0;
}