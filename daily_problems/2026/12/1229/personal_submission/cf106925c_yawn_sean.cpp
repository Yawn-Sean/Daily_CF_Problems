#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;
using ll = long long;
using ld = long double;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	while (t --) {
		int n;
		cin >> n;

		ll mn = 1e18, mx = 0;
		ll g = 0;

		ll last = -1;

		for (int i = 0; i < n; i ++) {
			ll x; cin >> x;

			mn = min(mn, x);
			mx = max(mx, x);

			if (last != -1) g = gcd(g, x - last);
			last = x;
		}

		if (mn == mx) cout << 1 << '\n';
		else {
			while (g % 2 == 0) g /= 2;
			cout << (mx - mn) / g + 1 << '\n';
		}
	}

	return 0;
}