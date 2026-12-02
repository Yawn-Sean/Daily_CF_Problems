#include<bits/stdc++.h>
using namespace std;

using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128_t;
namespace rgs = ranges;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int n;
	cin >> n;
	vector<int> a(n + 1);
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}

	i64 ans = -1;
	for (int i = 1; i <= n; i++) {
		ans += (a[i] != a[i - 1]);
	}

	a.erase(unique(a.begin() + 1, a.end()), a.end());

	if (a.size() <= 3) {
		cout << 0;
		return 0;
	}

	vector<i64> cnt(n  + 1);
	for (int i = 1; i < a.size(); i++) {
		if (i == 1) {
			if (a[i] != a[i + 1]) {
				cnt[a[i]]++;
			}
		} else if (i == a.size() - 1) {
			if (a[i] != a[i - 1]) {
				cnt[a[i]]++;
			}
		} else {
			cnt[a[i]] += (a[i - 1] != a[i]) + (a[i] != a[i + 1]) - (a[i - 1] != a[i + 1]);
		}
	}

	cout << ans - *rgs::max_element(cnt);
	return 0;
}