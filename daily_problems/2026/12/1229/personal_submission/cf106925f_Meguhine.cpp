struct Main {
    int n, m;
    LL ans; // ans count max don't need change; so output (n - ans)
    vector<LL> a, b; // a is original time; b is (a[i] - a'[fa[i]])
    vector<int> c; // c is count for ans
    vector<int> fa;
    vector<vector<int>> son;
    vector<unordered_map<LL, int>> cnt;
    void main() {
        read_and_init();
        work();
    }
    void read_and_init() {
        // read
        cin >> n >> m;
        a.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) cin >> a[i];
        // init
        ans = n;
        b.assign(n + 1, 0);
        c.assign(n + 1, 1);
        fa.assign(n + 1, 0);
        iota(all(fa), 0);
        son.assign(n + 1, {});
        for (int i = 1; i <= n; ++i) son[i] = {i};
        cnt.assign(n + 1, {});
        for (int i = 1; i <= n; ++i) cnt[i] = {{a[i], 1}};
    }
    void add(int u, int x) { // need b[x] to be updated correctly outside
        assert(fa[u] == u);
        assert(fa[x] != u);
        if (updmx(c[u], ++cnt[u][a[x] - b[x]])) ++ans;
        fa[x] = u;
        son[u].push_back(x);
    }
    void work() {
        for (int t = 0; t < m; ++t) {
            int u, v;
            LL d;
            cin >> u >> v >> d;
            d = -d; // 因为下面写反了 ...
            int fau = fa[u], fav = fa[v];
            assert(fa[fau] == fau);
            assert(fa[fav] == fav);
            if (fau == fav) {
                if (b[u] - b[v] != d)
                    cout << "-1\n";
                else
                    cout << (n - ans) << "\n";
                continue;
            }
            if (son[fav].size() > son[fau].size()) {
                swap(u, v);
                swap(fau, fav);
                d = -d;
            }
            // merge v into u since son[u].size() >= son[v].size()
            ans -= c[fav];
            // (b[u] + b[fau]) - (b[v] + b[fav]) == d
            // b[fav] == b[u] + b[fau] - (b[v] + d)
            b[fav] = b[u] - (b[v] + d);
            add(fau, fav);
            for (auto x : son[fav]) {
                if (x == fav) continue;
                b[x] += b[fav];
                add(fau, x);
            }
            cout << (n - ans) << "\n";
        }
    }
};
