#include<bits/stdc++.h>
using namespace std;

using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128_t;
namespace rgs = ranges;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	string s;
	cin >> s;
	int n = s.size();

	array<i64, 2> ans = {n + 10, 0};
	vector<i64> cnt(2);
	cnt[0] = rgs::count(s, '0'), cnt[1] = n - cnt[0];
	for (int i = 0; i < n; i++) {
		if (i & 1 ^ 1) {
			s[i] = (s[i] - '0' ^ 1) + '0';
		}
		swap(cnt[0], cnt[1]);

		cnt[s[i] - '0']--, cnt[(s[i] - '0') ^ 1]++;
		ans[0] = min(ans[0], cnt[1]), ans[1] = max(ans[1], cnt[1]);
	}

	cout << ans[0] << " " << ans[1];
	return 0;
}