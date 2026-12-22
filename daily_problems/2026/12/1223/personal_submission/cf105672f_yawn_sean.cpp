#include <bits/stdc++.h>
#include "atcoder/fenwicktree.hpp"
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;
using ll = long long;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	while (t --) {
		int n, k;
		cin >> n >> k;

		vector<ll> acc(n + 1);
		ll cur = 0;

		for (int i = 1; i <= n; i ++) {
			int x; cin >> x;
			cur += x - k;
			acc[i] = cur;
		}

		auto vals = acc;
		sort(vals.begin(), vals.end());

		atcoder::fenwick_tree<int> fen(n + 1);
		ll ans = 1ll * (n + 1) * n / 2;

		for (auto &x: acc) {
			int p = lower_bound(vals.begin(), vals.end(), x) - vals.begin();
			ans -= fen.sum(p + 1, n + 1);
			fen.add(p, 1);
		}

		vector<ll> pref(n + 1, 0), suff(n + 1, 0);

		{
			map<ll, int> mp;
			cur = 0;

			for (int i = 0; i <= n; i ++) {
				if (mp.find(acc[i] + 1) != mp.end()) {
					cur += mp[acc[i] + 1];
				}
				mp[acc[i]] ++;
				pref[i] = cur;
			}
		}

		{
			map<ll, int> mp;
			cur = 0;

			for (int i = n; i >= 0; i --) {
				if (mp.find(acc[i] - 1) != mp.end()) {
					cur += mp[acc[i] - 1];
				}
				mp[acc[i]] ++;
				suff[i] = cur;
			}
		}

		ll mn = 1e18;
		for (int i = 0; i < n; i ++) mn = min(mn, pref[i] + suff[i + 1]);

		cout << ans + pref[n] - mn << '\n';
	}

	return 0;
}