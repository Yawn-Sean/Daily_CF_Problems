struct Main {
    int n;
    vector<vector<int>> e;
    vector<bool> p; // parity
    vector<int> ans;
    void main() {
        read();
        p.assign(n, 0);
        dfs(0, 0);
        if (!work())
            cout << "-1\n";
        else {
            for (auto x : ans) cout << x << " ";
            cout << "\n";
        }
    }
    void read() {
        cin >> n;
        e.assign(n, {});
        for (int u, v, i = 1; i < n; ++i) {
            cin >> u >> v;
            e[--u].push_back(--v);
            e[v].push_back(u);
        }
    }
    void dfs(int u, int fa) {
        p[u] = p[fa] ^ 1;
        for (auto v : e[u])
            if (v != fa) dfs(v, u);
    }
    bool work() {
        ai2 a{};
        array<vector<int>, 2> b;
        b[0].reserve(n), b[1].reserve(n);
        for (int u = 0; u < n; ++u) ++a[p[u]], b[__builtin_popcount(u) & 1].push_back(u);
        bool ok = 0;
        if (a[0] == int(b[0].size()) && a[1] == int(b[1].size()))
            ok = 1;
        else {
            swap(b[0], b[1]);
            if (a[0] == int(b[0].size()) && a[1] == int(b[1].size())) ok = 1;
        }
        if (!ok) return 0;
        ans.assign(n, 0);
        for (int u = 0; u < n; ++u) {
            bool c = p[u];
            ans[u] = b[c].back();
            b[c].pop_back();
        }
        return 1;
    }
};
