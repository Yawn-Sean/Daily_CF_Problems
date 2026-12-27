constexpr int MOD = int(1e9) + 7;
LL calc(const LL n, const LL k) {
    LL res = 0;
    if (n - k - k + 2 >= 1)
        res = ((n - k + 1) + (n - k - k + 2)) * k % MOD;
    else
        res = ((n - k + 1) + 1) * (n - k + 1) % MOD;
    if ((res -= (n - k + 1)) < 0) res += MOD;
    return res;
}
void solve() {
    LL n, m, k;
    cin >> n >> m >> k;
    LL ans = (n - k + 1) * (m - k + 1) % MOD;
    ans = ans * ans % MOD;
    LL sub = calc(n, k) * calc(m, k) % MOD;
    if ((ans -= sub) < 0) ans += MOD;
    cout << ans << "\n";
}
