#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, m;
	cin >> n >> m;

	for (int i = 0; i < n; i ++) {
		for (int j = 0; j < m; j ++) {
			cout << (1ll << (i + j)) + i << " \n"[j == m - 1];
		}
	}

	return 0;
}