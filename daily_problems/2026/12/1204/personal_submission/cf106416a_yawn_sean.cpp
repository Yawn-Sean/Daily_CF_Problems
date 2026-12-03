#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, l;
	cin >> n >> l;

	vector<pair<int, int>> ants(n);
	for (auto &[x, y]: ants) cin >> x;
	for (auto &[x, y]: ants) cin >> y;

	sort(ants.begin(), ants.end());

	bool flg = true;

	for (int i = 1; i < n; i ++) {
		if (ants[i].first == ants[i - 1].first) flg = false;
		if (ants[i].second < ants[0].second) ants[i].second += l;
		if (ants[i].second <= ants[i - 1].second) flg = false;
	}

	if (!flg) return cout << '*', 0;

	long long ans = 1e18;

	for (int dx = -1; dx <= 1; dx ++) {
		long long cur = 0;
		for (auto &[x, y]: ants) {
			cur = max(cur, abs((long long)x - y - dx * l));
		}
		ans = min(ans, cur);
	}

	cout << ans;

	return 0;
}