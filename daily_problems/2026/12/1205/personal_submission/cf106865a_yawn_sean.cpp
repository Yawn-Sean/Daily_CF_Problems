#include <bits/stdc++.h>
#include "atcoder/lazysegtree.hpp"
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int op(int x, int y) {return max(x, y);}

int e() {return 0;}

int add(int x, int y) {return x + y;}

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;

	while (t --) {
		int n, q;
		cin >> n >> q;

		string s1, s2;
		cin >> s1 >> s2;

		for (int i = 0; i < n; i += 2) {
			s1[i] ^= 3;
			s2[i] ^= 3;
		}

		vector<int> diff(n);

		for (int i = 1; i < n; i ++) {
			if (s1[i] != s1[i - 1]) diff[i] --;
			if (s2[i] != s2[i - 1]) diff[i] ++;
		}

		for (int i = n - 1; i >= 1; i --) {
			diff[i - 1] += diff[i];
		}

		if (s1.back() != s2.back() || *max_element(diff.begin(), diff.end()) > 0)
			cout << "NO\n";
		else {
			cout << "YES\n";

			long long ans = 0;
			int pt = -1;

			for (int i = 0; i < n; i ++) {
				if (pt >= i && s1[pt] == s2[i]) continue;
				if (pt < i && s1[i] == s2[i]) continue;

				pt = max(pt, i + 1);
				while (s1[pt] != s2[i]) pt ++;
				ans += pt - i;
			}

			cout << ans << '\n';
		}

		atcoder::lazy_segtree<int, op, e, int, add, add, e> seg(diff);

		while (q --) {
			char tp; int idx;
			cin >> tp >> idx;

			idx --;

			if (tp == 'X') {
				int w0 = 0, w1 = 0;

				if (idx && s1[idx - 1] != s1[idx]) w0 ++;
				if (idx + 1 < n && s1[idx + 1] != s1[idx]) w1 ++;

				s1[idx] ^= 3;

				if (idx && s1[idx - 1] != s1[idx]) w0 --;
				if (idx + 1 < n && s1[idx + 1] != s1[idx]) w1 --;

				if (w0) seg.apply(0, idx + 1, w0);
				if (w1) seg.apply(0, idx + 2, w1);
			}
			else {
				int w0 = 0, w1 = 0;

				if (idx && s2[idx - 1] != s2[idx]) w0 --;
				if (idx + 1 < n && s2[idx + 1] != s2[idx]) w1 --;

				s2[idx] ^= 3;

				if (idx && s2[idx - 1] != s2[idx]) w0 ++;
				if (idx + 1 < n && s2[idx + 1] != s2[idx]) w1 ++;

				if (w0) seg.apply(0, idx + 1, w0);
				if (w1) seg.apply(0, idx + 2, w1);
			}

			cout << (s1.back() == s2.back() && seg.all_prod() <= 0 ? "YES" : "NO") << '\n';
		}
	}

	return 0;
}