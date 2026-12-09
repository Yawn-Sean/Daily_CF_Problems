#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;

	vector<pair<int, int>> pts(n);
	for (auto &[x, y]: pts) cin >> x >> y;

	int k = n / 2;
	long double ans = 0, pi = acosl(-1);

	cout << fixed << setprecision(15);
	
	if (n == 1) {
		cout << pi * hypot(pts[0].first, pts[0].second);
		return 0;
	}

	for (int i = 0; i < n; i ++) {
		vector<long double> angles;

		for (int j = 0; j < n; j ++) {
			if (j != i) {
				auto [x1, y1] = pts[i];
				auto [x2, y2] = pts[j];
				angles.emplace_back(atan2l(y2 - y1, x2 - x1));
			}
		}

		sort(angles.begin(), angles.end());

		for (int j = 0; j < n - 1; j ++)
			angles.emplace_back(angles[j] + 2 * pi);
		
		long double total = 0;
		for (int j = 0; j < n - 1; j ++) {
			long double l1 = angles[j] + pi, r1 = angles[j + 1] + pi;
			long double l2 = angles[j + k], r2 = angles[j + 1 + k];
			long double delta = max((long double)0, min(r1, r2) - max(l1, l2));
			total += delta;
		}

		ans += total * hypotl(pts[i].first, pts[i].second);
	}

	cout << ans / 2;

	return 0;
}
