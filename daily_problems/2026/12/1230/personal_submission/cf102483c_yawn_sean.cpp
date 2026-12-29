#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;
using ll = long long;
using ld = long double;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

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

	vector<pair<ld, ld>> pts(n);

	int cnt = 0;
	ld deg = acosl(-1) / 2 / n;

	auto dfs = [&] (auto &self, int u, int p) -> void {
		auto [x, y] = pts[u];
		for (auto &v: path[u]) {
			if (v != p) {
				ld dx = cosl(cnt * deg);
				ld dy = sinl(cnt * deg);
				cnt ++;
				pts[v] = {x + dx, y + dy};
				self(self, v, u);
			}
		}
	};

	dfs(dfs, 0, -1);

	cout << fixed << setprecision(10);
	for (auto &[x, y]: pts) cout << x << ' ' << y << '\n';

	return 0;
}