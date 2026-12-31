#include<bits/stdc++.h>
using namespace std;

using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128_t;
namespace rgs = ranges;

constexpr int inf = 1e9;

void solve() {
	int n;
	cin >> n;
	vector<int> a(n + 1);
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}

	queue<int> que;
	vector<int> dist(n + 1, inf);
	vector<vector<int>> edge(n + 1);
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		edge[u].push_back(v);
		edge[v].push_back(u);
		if (a[u] != a[v]) {
			dist[u] = dist[v] = 1;
			que.push(u), que.push(v);
		}
	}

	while (!que.empty()) {
		int u = que.front();
		que.pop();
		for (const auto& v : edge[u]) {
			if (a[u] == a[v] && dist[v] > dist[u] + 1) {
				dist[v] = dist[u] + 1;
				que.push(v);
			}
		}
	}

	for (int i = 1; i <= n; i++) {
		if (dist[i] != inf) {
			cout << dist[i] << " ";
		} else {
			cout << "-1 ";
		}
	}
	cout << "\n";
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t;
	cin >> t;
	while (t--) {
		solve();
	}
	return 0;
}