#include<bits/stdc++.h>
using namespace std;

using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128_t;
namespace rgs = ranges;

template <class T>
struct BIT {
	int n;
	vector<T> w;
	BIT(int n) {
		w.resize(n + 1);
		this->n = n;
	}

	void add(int x, T v) {
		while (x <= n) {
			w[x] += v;
			x += x & -x;
		}
	}

	T ask(int x) {
		T ans = 0;
		while (x) {
			ans += w[x];
			x -= x & -x;
		}
		return ans;
	}
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	i64 n, d;
	cin >> n >> d;
	vector<array<i64, 4>> f(n + 1);
	for (int i = 1; i <= n; i++) {
		i64 x, y, w;
		cin >> x >> y >> w;
		f[i] = {x, y, w, i};
	}

	auto nf = f;
	sort(f.begin() + 1, f.end(), [&](auto x, auto y) {
		return x[0] * y[1] - x[1] * y[0] > 0;
	});
	sort(nf.begin() + 1, nf.end(), [&](auto x, auto y) {
		return (x[0] - d) * y[1] - x[1] * (y[0] - d) < 0;
	});

	BIT<i64> bt(n + 2);
	vector<int> pos(n + 1);
	for (int i = 1; i <= n; i++) {
		pos[nf[i][3]] = i;
		bt.add(i, nf[i][2]);
	}

	i64 ans = 0;
	for (int i = 1; i <= n; i++) {
		auto [x, y, w, id] = f[i];
		ans += bt.ask(pos[id] - 1) * w;
		bt.add(pos[id], -nf[pos[id]][2]);
	}

	cout << ans;
	return 0;
}