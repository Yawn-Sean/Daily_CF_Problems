#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

	int k; cin >> k;

	for (int i = 1; i <= k; i ++) {
		cout << 4 << '\n';
		cout << "2 0\n";
		cout << "1 " << i + 1 << '\n';
		cout << "-2 " << -(2 * i + 1) << '\n';
		cout << "1 " << i << '\n';
	}

    return 0;
}