#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	while (t --) {
		int n;
		cin >> n;

		vector<set<int>> guess(n + 1);
		vector<int> c1(n + 1, 0);
		map<pair<int, int>, int> mp;

		for (int i = 1; i <= n; i ++) {
			int x, y;
			cin >> x >> y;

			if (x > y) swap(x, y);
			guess[i] = {x, y};
			c1[x] ++, c1[y] ++;
			mp[{x, y}] ++;
		}

		vector<pair<int, int>> ans;

		for (auto &[k, v]: mp) {
			auto [x, y] = k;
			if (v == 1 && c1[x] + c1[y] == n - 1 && guess[x].find(y) == guess[x].end() && guess[y].find(x) == guess[y].end()) {
				ans.emplace_back(k);
			}
		}

		sort(ans.begin(), ans.end());

		cout << ans.size() << '\n';
		for (auto &[x, y]: ans) cout << x << ' ' << y << '\n';
	}

	return 0;
}