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
		int n, q;
		cin >> n >> q;

		vector<int> parent(n), sz(n, 1), mx(n, 1);
		vector<ll> to_parent(n);
		vector<map<ll, int>> cnt(n);

		iota(parent.begin(), parent.end(), 0);

		for (int i = 0; i < n; i ++) {
			int x; cin >> x;
			cnt[i][x] ++;
		}

		auto find_parent = [&] (int x) -> pair<ll, int> {
			ll cur = 0;
			while (parent[x] != x) {
				cur += to_parent[x];
				x = parent[x];
			}
			return {cur, x};
		};

		int ans = 0;

		while (q --) {
			int u, v, w;
			cin >> u >> v >> w;
			u --, v --;

			auto [wu, pu] = find_parent(u);
			auto [wv, pv] = find_parent(v);

			if (pu == pv) {
				if (wv - wu != w) cout << -1 << '\n';
				else cout << ans << '\n';
			}
			else {
				if (sz[pu] > sz[pv]) {
					swap(pu, pv);
					swap(wu, wv);
					w = -w;
				}

				parent[pu] = pv;
				to_parent[pu] = -w - wu + wv;

				ans -= sz[pu] - mx[pu];
				ans -= sz[pv] - mx[pv];

				for (auto &[k, v]: cnt[pu]) {
					cnt[pv][k + (w + wu - wv)] += v;
					mx[pv] = max(mx[pv], cnt[pv][k + (w + wu - wv)]);
				}

				cnt[pu].clear();
				sz[pv] += sz[pu];
				ans += sz[pv] - mx[pv];

				cout << ans << '\n';
			}
		}
	}

	return 0;
}