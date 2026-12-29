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

		vector<vector<int>> path(n);
		for (int i = 0; i < n - 1; i ++) {
			int u, v;
			cin >> u >> v;
			u --, v --;
			path[u].emplace_back(v);
			path[v].emplace_back(u);
		}

		int c1 = 0;
		vector<int> cols(n);

		auto dfs = [&] (auto &self, int u, int p) -> void {
			c1 += cols[u];
			for (auto &v: path[u]) {
				if (v != p) {
					cols[v] = cols[u] ^ 1;
					self(self, v, u);
				}
			}
		};

		dfs(dfs, 0, -1);

		vector<int> w0, w1;
		for (int i = 0; i < n; i ++) {
			if (__popcount(i) & 1) w1.emplace_back(i);
			else w0.emplace_back(i);
		}

		if (w1.size() != c1) swap(w0, w1);
		if (w1.size() != c1) cout << "-1\n";
		else {
			for (int i = 0; i < n; i ++) {
				if (cols[i]) cout << w1.back() << ' ', w1.pop_back();
				else cout << w0.back() << ' ', w0.pop_back();
			}
			cout << '\n';
		}
	}

	return 0;
}