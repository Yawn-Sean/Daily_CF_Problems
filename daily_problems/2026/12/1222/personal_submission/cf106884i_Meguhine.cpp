struct Main {
    int n, ans = 0;
    vector<int> a, b, c;
    vector<bool> vis;
    void main() {
        cin >> n;
        a.assign(n + 1, -1);
        for (int i = 1; i <= n; ++i) cin >> a[i];
        c.assign(n + 1, -1);
        for (int i = 1; i <= n; ++i) cin >> c[i];
        vis.assign(n + 1, 0);
        b.reserve(n);
        for (int i = 1; i <= n; ++i) {
            if (vis[i]) continue;
            b.clear();
            int j = i;
            while (!vis[j]) {
                vis[j] = 1;
                b.push_back(c[j]);
                j = a[j];
            }
            while (b.size() > 1 && b.back() == b[0]) {
                ++ans;
                b.pop_back();
            }
            ans += int(b.size()) - 1;
            int cnt = 1;
            for (int last = b[0], k = 1; k < int(b.size()); ++k) {
                if (last != b[k]) {
                    ++cnt;
                    last = b[k];
                }
            }
            assert(cnt == 1 || cnt % 2 == 0);
            ans += cnt / 2;
        }
        cout << ans << "\n";
    }
};
