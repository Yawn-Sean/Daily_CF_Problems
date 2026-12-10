#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	while (t --) {
		int l, r;
		cin >> l >> r;

		int w = sqrt(l);
		if (w * w < l) w ++;

		int ans = max(w * w - r, 0) + 1;
		if (r - l > 1) ans = min(ans, 3);

		cout << ans << '\n';
	}

	return 0;
}