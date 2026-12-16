#include <bits/stdc++.h>
#include "atcoder/dsu.hpp"
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

	int n, m;
	cin >> n >> m;

	int idx = 0;
	atcoder::dsu uf(n + m);

	for (int i = 0; i < n + m; i ++) {
		int x = i % n, y = n + i % m;
		if (uf.merge(x, y)) idx = i;
	}

	uf.init();

	for (int i = 0; i < idx; i ++) {
		int x = i % n, y = n + i % m;
		uf.merge(x, y);
	}

	int rt = uf.leader(n + idx % m);

	for (int i = 0; i < n; i ++) cout << (uf.leader(i) == rt ? 'b' : 'a');
	cout << '\n';

	for (int i = 0; i < m; i ++) cout << (uf.leader(n + i) == rt ? 'b' : 'a');
	cout << '\n';

    return 0;
}