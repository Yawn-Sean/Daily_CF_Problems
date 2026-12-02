#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128_t;
namespace rgs = ranges;

constexpr int md = 998244353;
constexpr int N = 2e5;

i64 qpow(i64 a, i64 b) {
    i64 ans = 1;
    a %= md;
    while (b) {
        if (b & 1) {
            ans = ans * a % md;
        }
        a = a * a % md;
        b >>= 1;
    }
    return ans;
}

vector<i64> F(N + 1), invF(N + 1);
void init() {
    F[0] = 1;
    for (int i = 1; i <= N; i++) {
        F[i] = F[i - 1] * i % md;
    }
    invF[N] = qpow(F[N], md - 2);
    for (int i = N - 1; i >= 0; i--) {
        invF[i] = invF[i + 1] * (i + 1) % md;
    }
}
i64 C(i64 a, i64 b) {
    if (a < 0 || b < 0 || b > a) {
        return 0;
    }

    return F[a] * invF[b] % md * invF[a - b] % md;
}

void add(i64& a, i64 b) {
    a += b;
    if (a >= md) {
        a -= md;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, U, L;
    cin >> n >> m >> U >> L;
    i64 D = U + n, R = L + m;

    init();

    auto get = [&](i64 x, i64 y) -> i64 {
        vector dp(x + 1, vector<i64>(y + 1));
        dp[0][0] = 1;
        for (int i = 1; i <= x; i++) {
            for (int j = 0; j <= y; j++) {
                if (j > i) {
                    break;
                }
                add(dp[i][j], dp[i - 1][j]);
                if (j) {
                    add(dp[i][j], dp[i][j - 1]);
                }
                if (i - j >= x - y + 1) {
                    dp[i][j] = 0;
                }
            }
        }
        return dp[x - 1][y];
    };

    i64 ans = get(D - 1, U) * get(R - 1, L) % md * C(n - 1 + m - 1 + U * 2 + L * 2, n - 1 + U * 2) % md;
    cout << ans;
    return 0;
}