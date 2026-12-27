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
		ll n, x;
		cin >> n >> x;

		if (x == 0) cout << 0 << '\n';
		else if (x == 1) cout << 1 << '\n' << 1 << '\n';
		else if (__builtin_clzll(x) < __builtin_clzll(n)) cout << -1 << '\n';
		else {
			vector<ll> ans;

			if (x % 4 == 1 || x % 4 == 2) {
				x ^= 1;
				ans.emplace_back(1);
			}

			ll w = 1ll << 63 - __builtin_clzll(x);

			if (x % 4 == 0) {
				if (x <= n) ans.emplace_back(x);
				else {
					ans.emplace_back(w);
					ans.emplace_back(x - w);
				}
			}
			else {
				if (x - 1 <= n) ans.emplace_back(x - 1);
				else {
					ans.emplace_back(w);
					ans.emplace_back(x - w - 1);
				}
			}

			cout << ans.size() << '\n';
			for (int i = 0; i < ans.size(); i ++) cout << ans[i] << " \n"[i + 1 == ans.size()];
		}
	}

	return 0;
}