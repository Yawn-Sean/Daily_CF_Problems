#include<bits/stdc++.h>
using namespace std;

using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128_t;
namespace rgs = ranges;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int r, c;
	cin >> r >> c;

	if (r == 2 || c == 2 || (r == c && (r == 3 || r == 4))) {
		cout << "*";
	} else {
		if (r != c) {
			cout << 1 << " " << 1;
		} else {
			cout << 1 << " " << 2;
		}
	}
	return 0;
}