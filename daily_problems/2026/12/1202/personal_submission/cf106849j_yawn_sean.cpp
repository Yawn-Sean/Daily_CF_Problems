#include <bits/stdc++.h>
#define debug(x) cerr << #x << " = " << x << endl;

using namespace std;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);

	int n, m;
	cin >> n >> m;

	if (min(n, m) <= 2) cout << '*';
	else if (n != m) cout << "1 1";
	else if (n <= 4) cout << '*';
	else cout << "1 2";

	return 0;
}