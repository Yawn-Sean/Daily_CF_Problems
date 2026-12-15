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

	long long m;
	cin >> m;

	int l = 0, r = *max_element(nums.begin(), nums.end());

	if (r >= m) cout << -1 << '\n';
	else {
		while (l <= r) {
			int mid = (l + r) / 2;

			long long w = mid;
			for (auto &x: nums) w += max(x - mid, 0);

			if (w >= m) l = mid + 1;
			else r = mid - 1;
		}
		cout << r << '\n';
	}

    return 0;
}