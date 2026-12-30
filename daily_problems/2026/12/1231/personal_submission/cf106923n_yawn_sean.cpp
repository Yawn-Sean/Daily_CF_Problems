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

		vector<int> nums(n);
		for (auto &x: nums) cin >> x;

		if (n == 3) {
			if (nums[0] == nums[1] && nums[1] == nums[2])
				cout << "1\n1 2 3\n";
			else cout << "-1\n";
		}
		else {
			cout << n / 4 * 4 + 4 << '\n';

			auto op = [&] (int x) -> void {
				cout << x << ' ' << x + 1 << ' ' << x + 2 << '\n';
				cout << x << ' ' << x + 1 << ' ' << x + 3 << '\n';
				cout << x << ' ' << x + 2 << ' ' << x + 3 << '\n';
				cout << x + 1 << ' ' << x + 2 << ' ' << x + 3 << '\n';
			};

			for (int i = 0; i < n / 4; i ++) op(i * 4 + 1);
			op(n - 3);
		}
	}

    return 0;
}