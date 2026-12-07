#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;

	int x = 0, y = 0;
	vector<pair<int, int>> pos, neg;

	for (int i = 0; i < n; i ++) {
		vector<pair<int, int>> pts(3);
		for (auto &[x, y]: pts) cin >> x >> y;

		{
			auto [x1, y1] = pts[0];
			auto [x2, y2] = pts[1];
			auto [x3, y3] = pts[2];

			if (1ll * (x2 - x1) * (y3 - y2) < 1ll * (x3 - x2) * (y2 - y1)) swap(pts[1], pts[2]);
		}

		int idx = min_element(pts.begin(), pts.end()) - pts.begin();

		x += pts[idx].first;
		y += pts[idx].second;

		for (int i = 1; i <= 3; i ++) {
			int dx = pts[(idx + i) % 3].first - pts[(idx + i - 1) % 3].first;
			int dy = pts[(idx + i) % 3].second - pts[(idx + i - 1) % 3].second;

			if (dx > 0 || (dx == 0 && dy > 0)) pos.emplace_back(dx, dy);
			else neg.emplace_back(dx, dy);
		}
	}

	sort(pos.begin(), pos.end(), [&] (pair<int, int> &pt1, pair<int, int> &pt2) {
		auto [x1, y1] = pt1;
		auto [x2, y2] = pt2;
		return 1ll * x1 * y2 > 1ll * x2 * y1;
	});

	sort(neg.begin(), neg.end(), [&] (pair<int, int> &pt1, pair<int, int> &pt2) {
		auto [x1, y1] = pt1;
		auto [x2, y2] = pt2;
		return 1ll * x1 * y2 > 1ll * x2 * y1;
	});

	long long ans = 1ll * x * x + 1ll * y * y;

	for (auto &[dx, dy]: pos) {
		x += dx, y += dy;
		ans = max(ans, 1ll * x * x + 1ll * y * y);
	}

	for (auto &[dx, dy]: neg) {
		x += dx, y += dy;
		ans = max(ans, 1ll * x * x + 1ll * y * y);
	}

	cout << ans;

	return 0;
}