#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	auto query = [&] (long long x) -> int {
		cout << "query " << x << endl;
		int w; cin >> w;
		return w;
	};

	int n;
	cin >> n;

	vector<int> ans = {query(0)};
	long long cur = 0;

	for (int i = 1; i < n; i ++) {
		int l = 1, r = 32;

		while (l <= r) {
			int mid = (l + r) / 2;
			if (query(cur | ((1ll << mid) - 1)) != ans.back()) r = mid - 1;
			else l = mid + 1;
		}

		cur &= ~((1ll << r) - 1);
		cur |= 1ll << r;
		ans.emplace_back(query(cur));
	}

	cout << "answer";
	for (int i = 0; i < n; i ++) cout << ' ' << ans[i];
	cout << endl;

	return 0;
}