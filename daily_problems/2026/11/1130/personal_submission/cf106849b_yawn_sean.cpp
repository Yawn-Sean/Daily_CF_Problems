#include <bits/stdc++.h>
#include "atcoder/fenwicktree.hpp"
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, d;
	cin >> n >> d;

	vector<array<int, 3>> pts(n);
	for (auto &[x, y, w]: pts) cin >> x >> y >> w;

	vector<int> ord1(n), ord2(n);
	
	iota(ord1.begin(), ord1.end(), 0);
	sort(ord1.begin(), ord1.end(), [&] (int i, int j) {
		return 1ll * pts[i][1] * pts[j][0] < 1ll * pts[i][0] * pts[j][1];
	});

	iota(ord2.begin(), ord2.end(), 0);
	sort(ord2.begin(), ord2.end(), [&] (int i, int j) {
		return 1ll * pts[i][1] * (d - pts[j][0]) < 1ll * (d - pts[i][0]) * pts[j][1];
	});

	vector<int> pos1(n);
	for (int i = 0; i < n; i ++) pos1[ord1[i]] = i;

	vector<int> p(n);
	for (int i = 0; i < n; i ++) p[i] = pos1[ord2[i]];

	atcoder::fenwick_tree<int> fen(n);
	long long ans = 0;

	for (auto &i: p) {
		ans += 1ll * pts[ord1[i]][2] * fen.sum(i, n);
		fen.add(i, pts[ord1[i]][2]);
	}

	cout << ans;

	return 0;
}