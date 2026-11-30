#include<bits/stdc++.h>
using namespace std;

using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128_t;
namespace rgs = ranges;

constexpr int inf = 1e9;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	cin >> n;
	vector<int> w(n + 1);
	for (int i = 1; i <= n; i++) {
		cin >> w[i];
	}

	vector<vector<int>> edge(n + 1);
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		edge[u].push_back(v);
		edge[v].push_back(u);
	}

	array<i64, 2> ans = {inf, 0};
	auto dfs = [&](this auto && dfs, int u, int fa)->array<i64, 2> {
		vector<array<i64, 2>> f;
		if (w[u]) {
			f.push_back({0, 1});
		}
		for (const auto& v : edge[u]) {
			if (v == fa) {
				continue;
			}
			auto [d, cnt] = dfs(v, u);
			f.push_back({d + 1, cnt});
		}

		rgs::sort(f);
		if (f.size() > 1) {
			int l, r;
			l = f[0][0], r = f[1][0];
			array<i64, 2> res = {inf, 0};
			i64 cnt0 = 0, cnt1 = 0;
			if (l == r) {
				res[0] = l * 2;
				i64 pre = 0;
				for (const auto& v : f) {
					if (v[0] == l) {
						res[1] += v[1] * pre;
						pre += v[1];
					}
				}
			} else {
				res[0] = l + r;
				for (const auto& v : f) {
					if (v[0] == l) {
						cnt0 += v[1];
					} else if (v[0] == r) {
						cnt1 += v[1];
					}
				}
				res[1] = cnt0 * cnt1;
			}

			if (res[0] < ans[0]) {
				ans = res;
			} else if (res[0] == ans[0]) {
				ans[1] += res[1];
			}
		}

		array<i64, 2> res = {inf, 0};
		for (const auto& v : f) {
			if (v[0] < res[0]) {
				res = v;
			} else if (v[0] == res[0]) {
				res[1] += v[1];
			}
		}

		return res;
	};

	auto g = dfs(1, 0);

	cout << ans[0] << " " << ans[1];
	return 0;
}