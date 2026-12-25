struct Main {
    int n, m;
    vector<vector<int>> a, b;
    void main() {
        cin >> n >> m;
        a.assign(n, vector<int>(m));
        b.assign(n, vector<int>(m));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j) {
                cin >> a[i][j];
                if ((i + j) & 1) b[i][j] = a[i][j];
            }
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j) {
                if ((i + j) & 1) continue;
                int x = f(i - 1, j) + f(i + 1, j) + f(i, j - 1) + f(i, j + 1);
                x %= 3;
                while (x != a[i][j]) {
                    b[i][j] += 5;
                    if (--x == -1) x = 2;
                }
            }
        int tot = 0;
        for (auto &v : b) tot += accumulate(all(v), 0);
        cout << tot << "\n";
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                for (int t = 0; t < b[i][j]; ++t)
                    cout << (i + 1) << " " << (j + 1) << "\n";
    }
    int f(int i, int j) const {
        if (0 <= i && i < n && 0 <= j && j < m) return a[i][j];
        return 0;
    }
};
