#include <bits/stdc++.h>

#define x first
#define y second

using namespace std;

typedef long long LL;
typedef pair<int, int> PII;
typedef pair<LL, LL> PLL;

const int MOD = 1e9 + 7;

/*
先算两个正方形随便放的方案数，再减去重叠的方案数

考虑重叠时的最小外接矩形，假设有 i 行 j 列
则 k <= i <= min(n, 2 * k - 1)
   k <= j <= min(m, 2 * k - 1)

一个 i * j 的矩形有 (n - i + 1) * (m - j + 1) 种放法

固定外接矩形后，分类讨论：
- i > k, j > k，红色正方形可以在四个角，有 4 种方案
- i = k, j > k，红色正方形可以在左右两侧，有 2 种方案
- i > k, j = k，红色正方形可以在上下两侧，有 2 种方案
- i = k, j = k，两个正方形完全重合，有 1 种方案

然后分别利用等差数列求和即可

1200？
*/

void solve() {
    LL n, m, k;
    cin >> n >> m >> k;

    LL tot = (n - k + 1) * (m - k + 1) % MOD;
    LL res = tot * tot % MOD;

    LL r = min(n, 2 * k - 1);
    LL c = min(m, 2 * k - 1);

    // i 从 k + 1 到 r，对 n - i + 1 求和
    LL s1 = (n - k + n - r + 1) * (r - k) / 2 % MOD;

    // j 从 k + 1 到 c，对 m - j + 1 求和
    LL s2 = (m - k + m - c + 1) * (c - k) / 2 % MOD;

    LL bad = 0;

    // i > k, j > k
    bad += 4 * s1 * s2 % MOD;

    // i = k, j > k
    bad += 2 * (n - k + 1) * s2 % MOD;

    // i > k, j = k
    bad += 2 * s1 * (m - k + 1) % MOD;

    // i = k, j = k
    bad += (n - k + 1) * (m - k + 1) % MOD;

    cout << (res - bad % MOD + MOD) % MOD << "\n";
}

int main() {
    #ifdef LOCAL_TEST
    freopen("in.txt", "r", stdin);
    freopen("out.txt", "w", stdout);
    #endif

    ios::sync_with_stdio(false);
    cin.tie(0);

    int T = 1;
    cin >> T;
    while (T--) {
        solve();
    }

    return 0;
}
