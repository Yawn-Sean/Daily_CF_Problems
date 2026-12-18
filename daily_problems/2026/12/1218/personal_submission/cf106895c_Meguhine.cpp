struct Main {
    int n;
    vector<ai2> a, ans;
    map<ai2, int> cnt;
    vector<int> deg;
    void main() {
        cin >> n;
        a.assign(n + 1, {});
        deg.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            auto &[u, v] = a[i];
            cin >> u >> v;
            if (u > v) swap(u, v);
            ++deg[u], ++deg[v], ++cnt[{u, v}];
        }
        ans.reserve(n);
        for (int i = 1; i <= n; ++i) {
            auto [u, v] = a[i];
            if (cnt[a[i]] != 1) continue;
            if (deg[u] + deg[v] != n - 1) continue; // 2 + (n - 3) == n - 1
            if (a[u][0] == v || a[u][1] == v) continue;
            if (a[v][0] == u || a[v][1] == u) continue;
            ans.push_back(a[i]);
        }
        sort(all(ans));
        cout << ans.size() << "\n";
        for (auto [u, v] : ans) cout << u << " " << v << "\n";
    }
};
