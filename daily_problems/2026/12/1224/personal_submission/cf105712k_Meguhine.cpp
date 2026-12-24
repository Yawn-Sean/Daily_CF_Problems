struct Main {
    int n;
    vector<vector<int>> e;
    vector<bool> sg, flip;
    LL ans = 0;
    void main() {
        read();
        work_sg();
        work_flip();
        work_ans();
        cout << ans << "\n";
    }
    void read() {
        cin >> n;
        e.assign(n + 1, {});
        for (int fa, u = 2; u <= n; ++u) {
            cin >> fa;
            e[fa].push_back(u);
        }
    }
    void work_sg() {
        sg.assign(n + 1, 0);
        auto dfs = [&](auto &&self, int u) -> void {
            for (auto v : e[u]) {
                self(self, v);
                if (sg[v] == 0) sg[u] = 1;
            }
        };
        dfs(dfs, 1);
    }
    void work_flip() {
        flip.assign(n + 1, 0);
        auto dfs = [&](auto &&self, int u) -> void {
            if (sg[u]) { // sg[u] == 1, 儿子中恰有 1 个 sg[v] == 0, 才可能 flip
                int cnt0 = 0;
                for (auto v : e[u])
                    if (sg[v] == 0) ++cnt0;
                if (cnt0 == 1)
                    for (auto v : e[u])
                        if (sg[v] == 0) {
                            flip[v] = 1;
                            self(self, v);
                        }
            } else { // sg[u] == 0, 儿子中全是 sg[v] == 1, 都可以 flip
                for (auto v : e[u]) {
                    flip[v] = 1;
                    self(self, v);
                }
            }
        };
        flip[1] = 1;
        dfs(dfs, 1);
    }
    void work_ans() {
        ai2 c{};
        for (int u = 1; u <= n; ++u) ++c[sg[u]];
        if (sg[1]) {
            ans += 2ll * c[0] * c[1] + 1ll * c[1] * c[1];
            for (int u = 1; u <= n; ++u)
                if (!flip[u] && !sg[u]) ans += c[0];
        } else {
            for (int u = 1; u <= n; ++u)
                if (flip[u] && !sg[u]) ans += c[0];
        }
    }
};
