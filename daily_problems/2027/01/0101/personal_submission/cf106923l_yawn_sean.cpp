#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;
using ll = long long;
using ld = long double;

#include "atcoder/segtree.hpp"

int op(int x, int y) {return min(x, y);}

int e() {return (int)2e9;}

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	while (t --) {
		int n, q;
		cin >> n >> q;

		vector<int> nums(n);
		for (auto &x: nums) cin >> x;

		for (int i = 0; i < n; i ++) nums[i] -= i * 2;

		atcoder::segtree<int, op, e> seg(nums);

		while (q --) {
			int k, s;
			cin >> k >> s;
			k --;
			cout << s + 2 * k + seg.prod(k, min(k + s + 1, n)) << '\n';
		}
	}

    return 0;
}