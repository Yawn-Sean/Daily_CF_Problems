#include <bits/stdc++.h>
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

		vector<int> p(n), cs(n);
		for (auto &x: p) cin >> x, x --;
		for (auto &x: cs) cin >> x;

		int ans = n;
		vector<int> vis(n);

		for (int i = 0; i < n; i ++) {
			if (!vis[i]) {
				ans --;
				int cur = i;
				while (!vis[cur]) {
					vis[cur] = 1;
					cur = p[cur];
				}
			}
		}

		int diff = 0;

		for (int i = 0; i < n; i ++) {
			if (cs[i] != cs[p[i]]) {
				diff ++;
			}
		}

		cout << ans + diff / 2 << '\n';
	}

	return 0;
}