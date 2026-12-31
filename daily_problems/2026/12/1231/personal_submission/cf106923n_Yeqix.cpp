#include<bits/stdc++.h>
using namespace std;

using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128_t;
namespace rgs = ranges;

void solve() {
	int n;
	cin >> n;
	vector<int> a(n + 1);
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}

	if (n == 3) {
		if (a[1] == a[2] && a[2] == a[3]) {
			cout << 1 << "\n1 2 3\n";
		} else {
			cout << "-1\n";
		}
		return;
	}

	vector<array<i64, 3>> ans;
	auto add = [&](i64 a, i64 b, i64 c, i64 d) {
		ans.push_back({a, b, d});
		ans.push_back({a, c, d});
		ans.push_back({b, c, d});
		ans.push_back({a, b, c});
	};

	for (int i = 4; i <= n / 4 * 4; i += 4) {
		add(i - 3, i - 2, i - 1, i);
	}

	add(n - 3, n - 2, n - 1, n);

	cout << ans.size() << '\n';
	for (const auto& [x, y, z] : ans) {
		cout << x << " " << y << " " << z << "\n";
	}
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t;
	cin >> t;
	while (t--) {
		solve();
	}
	return 0;
}