constexpr int MOD = int(1e9) + 7;
constexpr int N = int(2e5 + 5);
LL pw2[N];
const bool __init_pw2 = []() -> bool {
    pw2[0] = 1;
    for (int x = 1; x < N; ++x)
        if ((pw2[x] = pw2[x - 1] << 1) >= MOD) pw2[x] -= MOD;
    return 1;
}();

struct Main {
    int n;
    string s;
    vector<int> cntl, sufr;
    LL ans = 0;
    void main() {
        cin >> n >> s;
        cntl.assign(n, 0);
        cntl[0] = s[0] == 'L';
        for (int i = 1; i < n; ++i) cntl[i] = cntl[i - 1] + (s[i] == 'L');
        sufr.assign(n, 0);
        sufr[n - 1] = s[n - 1] == 'R';
        for (int i = n - 2; i >= 0; --i) sufr[i] = sufr[i + 1] + (s[i] == 'R');
        for (int i = 0; i < n - 1; ++i) {
            if (s[i] == 'R') continue;
            LL res = 1;
            if (i - 1 >= 0) res = pw2[cntl[i - 1]];
            if (i + 2 < n) res *= pw2[sufr[i + 2]];
            ans += res % MOD;
        }
        if (1 < n) ans += (pw2[sufr[1]] - 1);
        ans = pw2[n] - 1 - ans % MOD;
        ans %= MOD;
        if (ans < 0) ans += MOD;
        cout << ans << "\n";
    }
};
