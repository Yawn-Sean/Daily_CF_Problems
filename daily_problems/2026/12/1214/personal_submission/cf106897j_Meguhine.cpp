struct Main {
    int n;
    vector<vector<vector<int>>> dp; // {t, l, r}
    vector<ai2> a;
    void main() {
        cin >> n;
        a.assign(n + 1, {});
        for (int i = 1; i <= n; ++i) cin >> a[i][0] >> a[i][1];
        dp.assign(n + 1, vector<vector<int>>(n * 2 + 2, vector<int>(n * 2 + 1, 0)));
        for (int l = a[n][0]; l >= 1; --l)
            for (int r = a[n][1]; r <= n * 2; ++r)
                dp[n][l][r] = 1;
        for (int i = n - 1; i >= 1; --i) {
            for (int l = 1; l <= n * 2; ++l)
                for (int r = l; r <= n * 2; ++r) {
                    dp[i][l][r] = dp[i + 1][l][r];
                    if (l <= a[i][0] && a[i][1] <= r) {
                        int res = 0;
                        for (int p = a[i][0]; p <= a[i][1]; ++p) {
                            updmx(res, dp[i + 1][l][p - 1] + dp[i + 1][p + 1][r]);
                        }
                        updmx(dp[i][l][r], res + 1);
                    }
                }
        }
        cout << dp[1][1][n * 2] << "\n";
    }
};

/*
感觉这种 dp 的形式很巧妙, 钦定一个点不会覆盖, 于是后面的区间只能在左边或者在右边选
同时又对区间本身做限制, 让一个区间不可能同时出现在被选点的左边和右边, 保证了不会算重
*/
