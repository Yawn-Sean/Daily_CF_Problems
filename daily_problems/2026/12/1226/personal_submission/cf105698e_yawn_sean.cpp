#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;
using ll = long long;

#include "atcoder/dsu.hpp"

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n;
	cin >> n;

	vector<int> z(n);
	for (auto &x: z) cin >> x;

	atcoder::dsu uf(n);
	int j;

	j = 0;
	z[0] = 0;

	vector<pair<int, int>> saved;

	for (int i = 1; i < n; i ++) {
		int w = 0;
		if (j + z[j] > i) w = min(j + z[j] - i, z[i - j]);
		while (w < z[i]) uf.merge(w, i + w), w ++;
		if (i + z[i] < n) saved.emplace_back(z[i], i + z[i]);
		if (i + z[i] > j + z[j]) j = i;
	}

	set<pair<int, int>> st;

	for (auto &[u, v]: saved) {
		u = uf.leader(u);
		v = uf.leader(v);
		if (u > v) swap(u, v);
		st.insert({u, v});
	}

	vector<int> s(n - 1);
	for (int i = 1; i < n; i ++) s[i - 1] = uf.leader(i);

	vector<int> ans(n - 1), tmp(n - 1);
	j = 0;

	for (int i = 1; i < n - 1; i ++) {
		if (j + ans[j] > i) ans[i] = min(j + ans[j] - i, ans[i - j]);
		while (i + ans[i] < n - 1 && s[ans[i]] == s[i + ans[i]]) ans[i] ++;
		if (i + ans[i] < n - 1) {
			int u = uf.leader(s[ans[i]]);
			int v = uf.leader(s[i + ans[i]]);
			if (u > v) swap(u, v);
			if (st.find({u, v}) == st.end()) tmp[i] = 1;
		}
		if (i + z[i] > j + z[j]) j = i;
	}

	for (int i = 0; i < n - 1; i ++) {
		if (tmp[i]) {
			ans[i] = -1;
		}
	}

	ans[0] = n - 1;

	for (int i = 0; i < n - 1; i ++) cout << ans[i] << " \n"[i == n - 1];

	return 0;
}