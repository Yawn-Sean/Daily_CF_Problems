#include <bits/stdc++.h>
#include "atcoder/dsu.hpp"
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, m;
	cin >> n >> m;

	vector<vector<int>> path(n);
	vector<pair<int, int>> edges(m);

	for (auto &[u, v]: edges) {
		cin >> u >> v;
		u --, v --;
		path[u].emplace_back(v);
		path[v].emplace_back(u);
	}

	vector<int> vis(n);
	int k; cin >> k;
	for (int i = 0; i < k; i ++) {
		int u; cin >> u;
		vis[u - 1] = 1;
	}

	atcoder::dsu uf(n);

	for (auto &[u, v]: edges) {
		if (vis[u] || vis[v]) continue;
		uf.merge(u, v);
	}

	vector<vector<int>> components(n);
	for (int i = 0; i < n; i ++) {
		if (!vis[i]) {
			components[uf.leader(i)].emplace_back(i);
		}
	}

	vector<int> chosen_vis(n, 0);

	for (auto &c: components) {
		int cur = 0;

		for (auto &u: c) {
			for (auto &v: path[u]) {
				if (vis[v] && !chosen_vis[v]) {
					chosen_vis[v] = 1;
					cur ++;
				} 
			}
		}

		if (cur == k) {
			cout << "YES\n";
			cout << c[0] + 1 << '\n';
			atcoder::dsu uf_new(n);

			for (auto &u: c) {
				for (auto &v: path[u]) {
					if (!vis[v] && uf_new.merge(u, v)) {
						cout << u + 1 << ' ' << v + 1 << '\n';
					} 
				}
			}

			for (auto &u: c) {
				for (auto &v: path[u]) {
					if (vis[v] && uf_new.merge(u, v)) {
						cout << u + 1 << ' ' << v + 1 << '\n';
					} 
				}
			}
			
			for (auto &[u, v]: edges) {
				if (uf_new.merge(u, v)) {
					cout << u + 1 << ' ' << v + 1 << '\n';
				}
			}

			return 0;
		}

		for (auto &u: c) {
			for (auto &v: path[u]) {
				chosen_vis[v] = 0;
			}
		}
	}

	cout << "NO\n";

	return 0;
}