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

		vector<int> parent(n);
		for (int i = 1; i < n; i ++) cin >> parent[i], parent[i] --;

		vector<int> c0(n, 0), dp(n, 0);

		for (int i = n - 1; i >= 1; i --) {
			if (!dp[i]) {
				dp[parent[i]] = 1;
				c0[parent[i]] ++;
			}
		}

		int w0 = 0, w1 = 0;
		for (int i = 0; i < n; i ++) {
			if (dp[i]) w1 ++;
			else w0 ++;
		}

		vector<int> changeable(n, 0);
		changeable[0] = 1;

		for (int i = 1; i < n; i ++) {
			if (changeable[parent[i]] && ((dp[i] == 0 && c0[parent[i]] == 1) || (dp[i] && dp[parent[i]] == 0))) {
				changeable[i] = 1;
			}
		}

		ll ans = 0;

		if (dp[0]) {
			for (int i = 0; i < n; i ++) {
				if (changeable[i] && !dp[i]) ans += w1;
				else ans += n;
			}
		}
		else {
			for (int i = 0; i < n; i ++) {
				if (changeable[i] && !dp[i]) ans += w0;
			}
		}

		cout << ans << '\n';
	}

	return 0;
}