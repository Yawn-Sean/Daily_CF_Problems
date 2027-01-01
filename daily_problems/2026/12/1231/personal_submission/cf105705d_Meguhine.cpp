struct Main {
    int n;
    vector<int> a, f;
    vector<vector<int>> e;
    void main() {
        read();
        if (*max_element(all(a)) == *min_element(all(a))) {
            for (int i = 0; i < n; ++i) cout << "-1" << " \n"[i + 1 == n];
            return;
        }
        f.assign(n, 1 << 30);
        init(0, 0); // find only subtree
        dfs(0, 0); // deal father
        for (int i = 0; i < n; ++i) cout << f[i] << " \n"[i + 1 == n];
    }
    void read() {
        cin >> n;
        a.assign(n, 0);
        for (auto &x : a) cin >> x;
        e.assign(n, {});
        for (int u, v, i = 1; i < n; ++i) {
            cin >> u >> v;
            e[--u].push_back(--v);
            e[v].push_back(u);
        }
    }
    void init(int u, int fa) {
        for (auto v : e[u]) {
            if (v == fa) continue;
            init(v, u);
            if (a[u] != a[v])
                f[u] = 1;
            else
                updmn(f[u], f[v] + 1);
        }
    }
    void dfs(int u, int fa) {
        if (a[u] != a[fa])
            f[u] = 1;
        else
            updmn(f[u], f[fa] + 1);
        for (auto v : e[u]) {
            if (v == fa) continue;
            dfs(v, u);
        }
    }
};
