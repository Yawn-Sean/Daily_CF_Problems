using LD = long double;
struct Main {
    int n, m, K;
    vector<int> a;
    vector<vector<ai2>> e;
    void main() {
        read();
        dijkstra();
        if (dis[n] == inf) return void(cout << "-1\n");
        init_f();
        iter();
        cout << fixed << setprecision(12) << ans << "\n";
    }
    void read() {
        cin >> n >> m >> K;
        a.assign(n + 1, 0);
        for (int u = 1; u <= n; ++u) cin >> a[u];
        e.assign(n + 1, {});
        for (int i = 0; i < m; ++i) {
            int u, v, w;
            cin >> u >> v >> w;
            e[u].push_back({v, w});
        }
    }
    using PLI = pair<LL, int>;
    static_assert(PLI{1ll, 0} < PLI{1ll, 1});
    static_assert(PLI{1ll, 1} < PLI{1ll, 0} == false);
    static constexpr LL inf = LL(1e18);
    priority_queue<PLI, vector<PLI>, greater<>> q;
    vector<LL> dis;
    void dijkstra() {
        dis.assign(n + 1, inf);
        q.emplace(dis[1] = 0, 1);
        while (q.size()) {
            auto [d, u] = q.top();
            q.pop();
            if (dis[u] != d) continue;
            for (auto [v, w] : e[u]) {
                if (updmn(dis[v], d + w)) q.emplace(d + w, v);
            }
        }
    }
    vector<PLI> f; // lines
    vector<LD> pivot; // x >= pivot[i] belongs to f[i]
    void init_f() {
        f.assign(n, {});
        for (int i = 0; i < n; ++i) f[i] = {dis[i + 1], a[i + 1]};
        // 第一轮筛 f
        sort(all(f));
        vector<bool> del(n);
        for (int j = 0, i = 1; i < n; ++i) {
            if (f[i].second >= f[j].second)
                del[i] = 1;
            else
                j = i;
        }
        int tot = 0;
        for (int i = 0; i < n; ++i) {
            if (!del[i]) f[tot++] = f[i];
        }
        f.resize(tot);
        // 第二轮通过交点筛 f
        vector<int> idx;
        idx.reserve(tot);
        for (int i = 0; i < tot; ++i) {
            while (idx.size() >= 2) {
                const int k = *(idx.end() - 2);
                const int j = *(idx.end() - 1);
                // x_jk := (f[j].first - f[k].first) / (f[k].second - f[j].second);
                // x_ik := (f[i].first - f[k].first) / (f[k].second - f[i].second);
                // x_ik <= x_jk
                if (
                    __int128_t(f[i].first - f[k].first) * (f[k].second - f[j].second) <=
                    __int128_t(f[j].first - f[k].first) * (f[k].second - f[i].second)
                )
                    idx.pop_back();
                else
                    break;
            }
            idx.push_back(i);
        }
        tot = int(idx.size());
        for (int i = 0; i < tot; ++i) f[i] = f[idx[i]];
        f.resize(tot);
        // 最终求交点
        pivot.assign(tot, LD(0.));
        for (int i = 1; i < tot; ++i)
            pivot[i] = LD(1e6) * (f[i].first - f[i - 1].first) / (f[i - 1].second - f[i].second);
#ifdef LOCAL
        dbg(f);
        dbg(pivot);
#endif
    }
    LD ans;
    void iter() {
        ans = LD(dis[n]);
        for (int idx = 0; idx < K; ++idx) {
            int l = 0, r = int(pivot.size()) - 1, opt = -1;
            while (l <= r) {
                const int mid = (l + r) >> 1;
                if (ans >= pivot[mid]) {
                    opt = mid;
                    l = mid + 1;
                } else
                    r = mid - 1;
            }
            assert(opt != -1);
            LD res = f[opt].second * ans + f[opt].first * LD(1e6);
            if (res < ans * LD(1e6)) ans = res / LD(1e6);
        }
    }
};
