struct Main {
    int n, m;
    vector<vector<int>> e;
    void main() {
        cin >> n >> m;
        e.assign(n + 1, {});
        for (int u, v, i = 0; i < m; ++i) {
            cin >> u >> v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        // 找一对没有的边, 赋值为 (1, 2) (2, 1)
        for (int u = 1; u <= n; ++u) {
            if (int(e[u].size()) == n - 1) continue;
            sort(all(e[u]));
            for (int i = 0, v = 1; v <= n; ++v) {
                if (u == v) continue;
                while (i < int(e[u].size()) && e[u][i] != v) ++i;
                if (i == int(e[u].size())) return output(u, v);
            }
        }
        cout << "No\n";
    }
    vector<int> p;
    void output(int i, int j) {
        p.assign(n + 1, 0);
        for (int x = 1, tot = n; x <= n; ++x)
            if (x != i && x != j) p[x] = tot--;
        cout << "Yes\n";
        p[i] = 1, p[j] = 2;
        for (int x = 1; x <= n; ++x) cout << p[x] << " \n"[x == n];
        p[i] = 2, p[j] = 1;
        for (int x = 1; x <= n; ++x) cout << p[x] << " \n"[x == n];
    }
};
