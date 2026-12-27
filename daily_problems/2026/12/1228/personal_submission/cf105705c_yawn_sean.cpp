#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;
using ll = long long;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	while (t --) {
		int n;
		cin >> n;

		int x1, x2;
		cin >> x1 >> x2;

		vector<pair<int, int>> intervals(n);
		for (auto &[l, r]: intervals) cin >> l >> r;

		sort(intervals.begin(), intervals.end());

		vector<int> pref_mx(n + 1, -1);
		vector<int> suff_mn(n + 1, (int)2e9);

		for (int i = 0; i < n; i ++) {
			auto [l, r] = intervals[i];
			pref_mx[i + 1] = max(pref_mx[i], r);
		}

		for (int i = n - 1; i >= 0; i --) {
			auto [l, r] = intervals[i];
			suff_mn[i] = min(suff_mn[i + 1], r);
		}

		int ans = 0;
		for (int i = 0; i < n; i ++) {
			auto [l, r] = intervals[i];
			int wl = max(x1, l);
			int wr = min({x2, pref_mx[i + 1], suff_mn[i + 1]});
			ans = max(ans, wr - wl);
		}

		cout << ans << '\n';
	}

	return 0;
}