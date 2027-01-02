using LD = long double;
constexpr LD pi = numbers::pi_v<LD>;
struct Main {
    int n, tot = 0;
    vector<vector<int>> e;
    LD angle;
    vector<LD> x, y;
    void main() {
        read();
        work();
        cout << fixed << setprecision(12);
        for (int i = 1; i <= n; ++i) cout << x[i] << " " << y[i] << "\n";
    }
    void read() {
        cin >> n;
        e.assign(n + 1, {});
        for (int u, v, i = 1; i < n; ++i) {
            cin >> u >> v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
    }
    void dfs(int u, int fa) {
        for (auto v : e[u]) {
            if (v == fa) continue;
            ++tot;
            x[v] = x[u] + cosl(tot * angle);
            y[v] = y[u] + sinl(tot * angle);
            dfs(v, u);
        }
    }
    void work() {
        angle = pi / 2 / n;
        x.assign(n + 1, LD(0.));
        y.assign(n + 1, LD(0.));
        dfs(1, 0);
    }
};
