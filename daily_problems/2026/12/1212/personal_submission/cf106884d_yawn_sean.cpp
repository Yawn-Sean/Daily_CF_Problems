#include <bits/stdc++.h>
#include "atcoder/modint.hpp"
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;
using mint = atcoder::modint1000000007;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, M = 1e6 + 5, mod = 1e9 + 7;
	cin >> n;

	vector<mint> cnt(M, 0);

	for (int i = 0; i < n; i ++) {
		int x; cin >> x;
		cnt[x] ++;
	}

	for (int i = 1; i < M; i ++) {
		for (int j = 2 * i; j < M; j += i) {
			cnt[i] += cnt[j];
		}
	}

	vector<mint> inv(M);
	inv[1] = 1;

	for (int i = 2; i < M; i ++) inv[i] = -inv[mod % i] * (mod / i);

	for (int i = 0; i < M; i ++) cnt[i] = cnt[i] * inv[n - cnt[i].val() + 1];

	for (int i = M - 1; i > 0; i --) {
		for (int j = 2 * i; j < M; j += i) {
			cnt[i] -= cnt[j];
		}
	}

	mint ans = 0;
	for (int i = 0; i < M; i ++) ans += i * cnt[i];
	for (int i = 1; i <= n; i ++) ans *= i;

	cout << ans.val() << '\n';

	return 0;
}