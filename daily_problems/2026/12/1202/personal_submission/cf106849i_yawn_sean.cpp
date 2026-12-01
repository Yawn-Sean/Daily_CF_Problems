#include <bits/stdc++.h>
#include "atcoder/segtree.hpp"
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

const int inf = 21e8, bound = 2e9 + 10;

typedef pair<int, int> node;

node op(node x, node y) {return max(x, y);}

node e() {return {-inf, -1};}

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;

	vector<int> tmpxs, tmpys;

	vector<array<int, 4>> rects(n + 1);
	rects[0] = {-bound, -bound, bound, bound};

	for (int i = 1; i <= n; i ++) {
		for (auto &v: rects[i]) {
			cin >> v;
		}
	}

	for (auto &[x1, y1, x2, y2]: rects) {
		tmpxs.emplace_back(x1);
		tmpxs.emplace_back(x2);
		tmpys.emplace_back(y1);
		tmpys.emplace_back(y2);
	}

	int q;
	cin >> q;

	vector<array<int, 3>> queries(q);

	for (auto &[x, y, r]: queries) {
		cin >> x >> y >> r;
		tmpxs.emplace_back(x);
		tmpys.emplace_back(y);
	}

	sort(tmpxs.begin(), tmpxs.end());
	tmpxs.erase(unique(tmpxs.begin(), tmpxs.end()), tmpxs.end());
	int kx = tmpxs.size();

	sort(tmpys.begin(), tmpys.end());
	tmpys.erase(unique(tmpys.begin(), tmpys.end()), tmpys.end());
	int ky = tmpys.size();

	auto posx = [&] (int x) -> int {
		return lower_bound(tmpxs.begin(), tmpxs.end(), x) - tmpxs.begin();
	};

	auto posy = [&] (int y) -> int {
		return lower_bound(tmpys.begin(), tmpys.end(), y) - tmpys.begin();
	};

	vector<vector<int>> adds(kx), removes(kx), queries_to_solve(kx);

	for (int i = 0; i <= n; i ++) {
		adds[posx(rects[i][0])].emplace_back(i);
		removes[posx(rects[i][2])].emplace_back(i);
	}

	for (int i = 0; i < q; i ++) {
		queries_to_solve[posx(queries[i][0])].emplace_back(i);
	}

	vector<int> parent(n + 1, -1), pos_query(q);
	atcoder::segtree<node, op, e> seg(ky);

	for (int i = 0; i < kx; i ++) {
		for (auto &j: adds[i]) {
			int p = posy(rects[j][1]);
			if (j) {
				int l = seg.min_left(p, [&] (node x) {return x.first <= rects[j][3];}) - 1;
				parent[j] = seg.get(l).second;
			}
			seg.set(p, {rects[j][3], j});
		}

		for (auto &j: queries_to_solve[i]) {
			int p = posy(queries[j][1]);
			int l = seg.min_left(p, [&] (node x) {return x.first < queries[j][1];}) - 1;
			pos_query[j] = seg.get(l).second;
		}

		for (auto &j: removes[i]) {
			int p = posy(rects[j][1]);
			seg.set(p, e());
		}
	}

	vector<vector<int>> nth_parent(20, vector<int>(n + 1, -1));
	nth_parent[0] = parent;

	for (int i = 0; i < 19; i ++) {
		for (int j = 0; j <= n; j ++) {
			if (nth_parent[i][j] >= 0) {
				nth_parent[i + 1][j] = nth_parent[i][nth_parent[i][j]];
			}
		}
	}

	auto isin = [&] (int i, int u) -> bool {
		auto [x1, y1, x2, y2] = rects[u];
		auto [x, y, r] = queries[i];
		return x1 <= x - r && x + r <= x2 && y1 <= y - r && y + r <= y2;
	};

	for (int i = 0; i < q; i ++) {
		int u = pos_query[i];

		if (isin(i, u)) continue;

		for (int j = 19; j >= 0; j --) {
			int nu = nth_parent[j][u];
			if (nu >= 0 && !isin(i, nu)) {
				u = nu;
			}
		}

		pos_query[i] = parent[u];
	}

	for (auto &x: pos_query) {
		if (x) cout << x << '\n';
		else cout << '*' << '\n';
	}

	return 0;
}