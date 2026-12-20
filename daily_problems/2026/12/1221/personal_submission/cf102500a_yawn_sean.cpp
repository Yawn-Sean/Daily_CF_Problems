#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;
using ll = long long;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, w;
	cin >> n >> w;

	vector<int> cnt(n, 0);
	vector<ll> ans(n, 0), cur(n, 0), ks(w + 1, 1), bs(w + 1, 0);

	for (int i = 0; i < w; i ++) {
		int m;
		cin >> m;

		while (m --) {
			int v;
			cin >> v;
			v --;
			ll total = ks[cnt[v]] * i + bs[cnt[v]];
			ks[cnt[v]] ++;
			bs[cnt[v]] = total - ks[cnt[v]] * i;

			ans[v] += ks[cnt[v]] * i + bs[cnt[v]] - cur[v];

			cnt[v] ++;
			cur[v] = ks[cnt[v]] * i + bs[cnt[v]];
		}
	}

	for (int i = 0; i < n; i ++) ans[i] += ks[cnt[i]] * w + bs[cnt[i]] - cur[i];

	cout << fixed << setprecision(10);

	for (int i = 0; i < n; i ++)
		cout << (long double)ans[i] / w << '\n';

	return 0;
}