struct Main {
    int n;
    vector<int> cnt;
    vector<char> dp;
    void main() {
        {
            int m;
            cin >> m >> n;
            cnt.assign(n + 1, 0);
            for (int i = 0; i < m; ++i) {
                int x;
                cin >> x;
                if (x > 1 && x <= n) ++cnt[x];
            }
        }
        dp.assign(n + 1, 0);
        dp[1] = 1;
        for (int x = 2; x <= n; ++x) {
            if (cnt[x] == 0) continue;
            const int m = n / x;
            int lim = [&]() {
                int cc = 1, res = x;
                while (res <= m) ++cc, res *= x;
                return cc;
            }();
            if (cnt[x] >= lim) {
                for (int i = 1; i <= m; ++i) dp[i * x] |= dp[i];
            } else {
                for (int _ = 0; _ < cnt[x]; ++_) {
                    for (int i = m; i >= 1; --i) {
                        dp[i * x] |= dp[i];
                    }
                }
            }
        }
        for (int x = n; x >= 1; --x) {
            if (dp[x]) {
                cout << x << "\n";
                return;
            }
        }
    }
};
