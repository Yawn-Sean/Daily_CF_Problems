void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    vector<LL> s(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        s[i] = s[i - 1] + a[i];
    }
    vector f(n + 1, vector<LL>(n + 1, 0));
    for (int i = 2; i <= n; ++i)
        for (int l = 1, r = i; r <= n; ++l, ++r)
            f[l][r] = max(
                f[l + 1][r] + abs(s[r] - s[l] - a[l]),
                f[l][r - 1] + abs(s[r - 1] - s[l - 1] - a[r])
            );
    cout << f[1][n] << "\n";
}
