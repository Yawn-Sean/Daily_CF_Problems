#include <bits/stdc++.h>
#include "atcoder/string"
#include "atcoder/segtree.hpp"
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int op(int x, int y) {return min(x, y);}

int e() {return (int)1e9;}

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, m;
	cin >> n >> m;

	vector<int> v1(n), v2(m);
	for (auto &x: v1) cin >> x;
	for (auto &x: v2) cin >> x;

	int l = n + m + max(n, m);
	
	for (int i = n; i < l; i ++) v1.emplace_back(v1[i - n]);
	for (int i = m; i < l; i ++) v2.emplace_back(v2[i - m]);

	auto w = v1;
	w.emplace_back(-1);
	for (auto &x: v2) w.emplace_back(9 - x);

	auto sa = atcoder::suffix_array(w);
	auto lcp = atcoder::lcp_array(w, sa);

	int totlen = sa.size();
	vector<int> pos(totlen);
	for (int i = 0; i < totlen; i ++) pos[sa[i]] = i;

	atcoder::segtree<int, op, e> seg(lcp);

	int q;
	cin >> q;

	while (q --) {
		long long w;
		cin >> w; w --;

		int a = w % n, b = w % m;
		int ans = v1[a] + v2[b];

		int left = pos[(a + 1) % n], right = pos[l + 1 + (b + 1) % m];
		if (left > right) swap(left, right);
		auto res = seg.prod(left, right);

		int pa = (a + 1 + res) % n, pb = (b + 1 + res) % m;
		if (v1[pa] + v2[pb] >= 10) ans ++;

		cout << ans % 10 << '\n';
	}

	return 0;
}