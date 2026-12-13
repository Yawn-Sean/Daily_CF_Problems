#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	while (t --) {
		int a, b;
		cin >> a >> b;

		if (a > b) swap(a, b);

		int ans = 2;
		if (a == 1) {
			if (b == 2) ans ++;
		}
		else {
			if (a == 2) ans ++;
			if (b == 2) ans ++;
			if (a == b) ans += 2;
			else if (b == a + 1) ans ++;
		}

		cout << 1ll * a * (a + 1) / 2 + 1ll * b * (b + 1) / 2 << ' ' << ans << '\n';
	}

	return 0;
}