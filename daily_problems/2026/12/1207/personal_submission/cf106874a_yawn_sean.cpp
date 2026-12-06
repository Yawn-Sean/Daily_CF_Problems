#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, q;
	cin >> n >> q;

	string s;
	cin >> s;

	vector<int> next_pos(n + 2, n + 1);

	char cur = ' ';
	int cnt = 0;

	for (int i = n - 1; i >= 0; i --) {
		if (s[i] == cur) cnt ++;
		else cur = s[i], cnt = 1;
		if (cnt >= s[i] - '0') next_pos[i] = i + s[i] - '0';
	}

	vector<vector<int>> path(n + 2);
	for (int i = 0; i <= n; i ++) path[next_pos[i]].emplace_back(i);

	vector<int> ls(n + 2), rs(n + 2);
	int tmstamp = 0;

	auto dfs = [&] (auto &self, int u) -> void {
		ls[u] = tmstamp ++;
		for (auto &v: path[u]) self(self, v);
		rs[u] = tmstamp;
	};

	dfs(dfs, n + 1);

	while (q --) {
		int l, r;
		cin >> l >> r;
		l --;
		cout << (ls[r] <= ls[l] && rs[l] <= rs[r] ? "YES" : "NO") << '\n';
	}

	return 0;
}