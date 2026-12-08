struct Main {
    int n, m;
    void main() {
        cin >> n >> m;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                cout << ((1ll << (i + j)) + i) << " \n"[j + 1 == m];
    }
};
