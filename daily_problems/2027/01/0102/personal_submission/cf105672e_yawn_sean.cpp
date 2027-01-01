#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;
using ll = long long;
using ld = long double;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	auto query1 = [&] (int x, int y) -> int {
		cout << "1 " << x << ' ' << y << endl;
		int w; cin >> w; return w;
	};

	auto query2 = [&] (int x, int y, int z) -> int {
		cout << "2 " << x << ' ' << y << ' ' << z << endl;
		int w; cin >> w; return w;
	};

	auto answer = [&] (vector<int> &ans) -> void {
		cout << '!'; for (auto &x: ans) cout << ' ' << x; cout << endl;
	};

	int t;
	cin >> t;

	while (t --) {
		int n;
		cin >> n;

		int l = 1, r = 2;

		for (int i = 3; i <= n; i ++) {
			if (query2(l, i, r)) continue;
			else if (query2(l, r, i)) r = i;
			else l = i;
		}

		if (!query1(l, r)) swap(l, r);

		vector<int> ans = {l, r};

		for (int i = 1; i <= n; i ++) {
			if (i != l && i != r) {
				int left = 0, right = ans.size() - 1;
				while (left <= right) {
					int mid = (left + right) / 2;
					if (query2(ans[0], i, ans[mid])) right = mid - 1;
					else left = mid + 1;
				}
				ans.insert(ans.begin() + left, i);
			}
		}

		answer(ans);
	}

    return 0;
}