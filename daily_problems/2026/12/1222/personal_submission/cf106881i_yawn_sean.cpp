#include <bits/stdc++.h>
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

		vector<int> nums(n);
		for (auto &x: nums) cin >> x;

		vector<int> f(n);
		vector<pair<int, ll>> stk;

		for (int i = 0; i < n; i ++) {
			int sz = 1;
			ll cur = nums[i] - i;

			while (!stk.empty()) {
				auto [sz1, cur1] = stk.back();
				if (cur1 * sz > cur * sz1) {
					cur += cur1;
					sz += sz1;
					stk.pop_back();
				}
				else break;
			}

			stk.emplace_back(sz, cur);
			f[i] = (cur + 1ll * (i + 1) * sz - 1) / sz;
		}

		int pt = 0;

		for (int i = 0; i < n; i ++) {
			while (pt < n && nums[i] + n - 1 >= f[pt]) pt ++;
			cout << n - pt + 1 << " \n"[i == n - 1];
		}
	}

	return 0;
}