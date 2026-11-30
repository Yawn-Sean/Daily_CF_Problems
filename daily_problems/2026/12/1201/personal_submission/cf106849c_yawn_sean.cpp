#include <bits/stdc++.h>
#include "atcoder/modint.hpp"
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;
using mint = atcoder::modint998244353;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int r, c, u, l;
	cin >> r >> c >> u >> l;

	auto f = [&] (int total_steps, int up, int bound) -> mint {
		vector<mint> dp(up + 1, 0);
		dp[0] = 1;

		for (int steps = 0; steps < total_steps; steps ++) {
			vector<mint> ndp(up + 1, 0);

			for (int i = 0; i <= up; i ++) {
				int x = steps - i * 2;
				if (x && i < up) ndp[i + 1] += dp[i];
				if (x + 1 < bound) ndp[i] += dp[i];
			}

			dp.swap(ndp);
		}

		return dp[up];
	};

	auto fac = [&] (int x) -> mint {
		mint ans = 1;
		for (int i = 1; i <= x; i ++) ans *= i;
		return ans;
	};

	auto comb = [&] (int x, int y) -> mint {
		return fac(x) / (fac(y) * fac(x - y));
	};

	mint ans = f(r - 1 + u * 2, u, r) * f(c - 1 + l * 2, l, c) * comb(r + c - 2 + u * 2 + l * 2, r - 1 + u * 2);

	cout << ans.val();

	return 0;
}