struct Main {
    int n, m;
    vector<int> fa;
    int get(int x) {
        while (x != fa[x]) x = fa[x] = fa[fa[x]];
        return x;
    }
    void main() {
        cin >> n >> m;
        fa.assign(n + m, 0);
        iota(all(fa), 0);
        int last = 0, i_last = 0;
        for (int i = 0, j = 0, idx = 0; idx < n + m; ++idx) {
            int ii = get(i), jj = get(j + n);
            if (ii != jj) fa[ii] = jj, last = idx, i_last = i;
            if (++i == n) i = 0;
            if (++j == m) j = 0;
        }
        iota(all(fa), 0);
        for (int i = 0, j = 0, idx = 0; idx < last; ++idx) {
            int ii = get(i), jj = get(j + n);
            if (ii != jj) fa[ii] = jj;
            if (++i == n) i = 0;
            if (++j == m) j = 0;
        }
        for (int i = 0; i < n; ++i) cout << "ab"[get(i) == get(i_last)];
        cout << "\n";
        for (int i = n; i < n + m; ++i) cout << "ab"[get(i) == get(i_last)];
        cout << "\n";
    }
};
