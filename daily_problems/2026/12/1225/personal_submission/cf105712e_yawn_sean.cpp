#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;
using ll = long long;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	while (t --) {
		int n, m;
		cin >> n >> m;

		vector<vector<int>> grid(n, vector<int>(m));
		for (auto &x: grid) for (auto &y: x) cin >> y;

		auto op = [&] (int x, int y) {
			if (x >= 0 && x < n && y >= 0 && y < m) {
				grid[x][y] --;
				if (grid[x][y] < 0) {
					if ((x + y) & 1) grid[x][y] = 4;
					else grid[x][y] = 2;
				}
			}
		};

		vector<pair<int, int>> dirs = {
			{-1, 0},
			{0, 1},
			{1, 0},
			{0, -1}
		};

		vector<pair<int, int>> ops;

		auto press = [&] (int x, int y) {
			ops.emplace_back(x, y);
			op(x, y);
			for (auto &[dx, dy]: dirs) op(x + dx, y + dy);
		};

		for (int i = 0; i < n; i ++) {
			for (int j = 0; j < m; j ++) {
				if ((i + j) % 2) {
					for (int w = 0; w < 5; w ++) {
						if ((grid[i][j] - w * 3) % 5 == 0) {
							for (int k = 0; k < w * 3; k ++) {
								press(i, j);
							}
							break;
						}
					}
				}
				else {
					for (int w = 0; w < 3; w ++) {
						if ((grid[i][j] - w * 5) % 3 == 0) {
							for (int k = 0; k < w * 5; k ++) {
								press(i, j);
							}
							break;
						}
					}
				}
			}
		}

		cout << ops.size() << '\n';
		for (auto &[x, y]: ops) cout << x + 1 << ' ' << y + 1 << '\n';
	}

	return 0;
}