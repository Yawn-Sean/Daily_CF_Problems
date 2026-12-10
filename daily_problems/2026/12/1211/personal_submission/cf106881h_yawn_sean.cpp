#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;

	vector<int> nums(n);
	for (auto &x: nums) cin >> x;

	vector<vector<int>> st(20, vector<int>(n));
	st[0] = nums;

	for (int i = 0; i < 19; i ++) {
		int w = 1 << i;
		for (int j = 0; j < n; j ++) {
			st[i + 1][j] = st[i][j];
			if (j + w < n) st[i + 1][j] = max(st[i + 1][j], st[i][j + w]);
		}
	}

	vector<vector<long long>> st_acc(20, vector<long long>(n + 1));

	for (int i = 0; i < 20; i ++) {
		int w = 1 << i;
		for (int j = 0; j < n; j ++) {
			st_acc[i][j + 1] = st[i][j];
			if (j + 1 >= w) st_acc[i][j + 1] += st_acc[i][j + 1 - w];
		}
	}

	auto query = [&] (int l, int r) -> long long {
		r ++;
		int w = __bit_width(r - l) - 1;
		return max(st[w][l], st[w][r - (1 << w)]);
	};

	int q;
	cin >> q;

	while (q --) {
		int l, r;
		cin >> l >> r;
		l --, r --;

		long long ans = 0;

		int wl = l, wr = r, vl = -1, vr = -1;
		int sz = 1, bit = 0;

		while (wl <= wr) {
			bit ++;

			int tot = (wr - wl + 1) / sz;
			int x = tot / 2, y = tot & 1;

			if (x) ans += st_acc[bit][wl + 2 * (x - 1) * sz + 1] - st_acc[bit][max(0, wl + 1 - 2 * sz)];

			if ((y & 1) && vl == -1) {
				y = 0;
				wr -= sz;
				vl = wr + 1;
				vr = r;
			}

			if (wl > wr) break;

			if (y == 0) {
				if (vl != -1) {
					vr = wl + 2 * sz - 1;
					ans += (vl <= vr ? query(vl, vr) : max(query(vl, r), query(l, vr)));
					wl += 2 * sz;
				}
			}
			else {
				wr -= sz;
				vl = wr + 1;
				ans += (vl <= vr ? query(vl, vr) : max(query(vl, r), query(l, vr)));
			}

			sz *= 2;
		}

		cout << ans << '\n';
	}

	return 0;
}