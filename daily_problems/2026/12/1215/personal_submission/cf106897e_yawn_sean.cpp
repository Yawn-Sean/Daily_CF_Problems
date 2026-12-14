#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	vector<int> prs;
	for (int i = 2; i <= 50; i ++) {
		bool flg = true;

		for (int j = 2; j < i; j ++) {
			if (i % j == 0) {
				flg = false;
			}
		}

		if (flg) prs.emplace_back(i);
	}

	int k = prs.size();

	vector<int> msks(2501, 0), cur(2501), vis(2501, 0);
	iota(cur.begin(), cur.end(), 0);

	for (int i = 0; i < k; i ++) {
		int p = prs[i];
		for (int j = p; j < 2501; j += p) {
			msks[j] |= 1 << i;
			while (cur[j] % p == 0) cur[j] /= p;
		}
	}

	vector<long double> subs(1 << k);
	subs[0] = 1;

	for (int i = 1; i < (1 << k); i ++) {
		int bit = __builtin_ctz(i);
		subs[i] = subs[i ^ (1 << bit)] * prs[bit];
	}

	cout << setprecision(10);

	int t;
	cin >> t;

	while (t --) {
		int n;
		cin >> n;

		vector<int> nums(n);
		for (auto &x: nums) cin >> x;

		long double ans = -1;

		for (int i = 0; i < (1 << k); i ++) {
			bool flg = true;
			long double res = subs[i];
			for (auto &v: nums) {
				if (msks[v] & i) continue;
				if (cur[v] == 1) {
					flg = false;
					break;
				}
				if (!vis[cur[v]]) {
					vis[cur[v]] = 1;
					res *= cur[v];
				}
			}

			if (flg && (ans < 0 || res < ans)) ans = res;

			for (auto &v: nums) vis[cur[v]] = 0;
		}

		cout << ans << '\n';
	}

	return 0;
}