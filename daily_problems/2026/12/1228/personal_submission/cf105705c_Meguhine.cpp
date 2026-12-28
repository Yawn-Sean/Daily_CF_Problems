struct Main {
    static constexpr int inf = 1 << 30;
    int n, x1, x2, ans = 0;
    vector<ai2> a;
    vector<int> suf_min_r;
    void main() {
        read();
        work();
        cout << ans << "\n";
    }
    void read() {
        cin >> n >> x1 >> x2;
        a.assign(n, {});
        for (auto &[l, r] : a) cin >> l >> r;
    }
    void work() {
        sort(all(a));
        suf_min_r.assign(n + 1, inf);
        for (int i = n - 1; i >= 0; --i) suf_min_r[i] = min(suf_min_r[i + 1], a[i][1]);
        int pre_max_r = a[0][1];
        for (int i = 0; i < n; ++i) {
            updmx(pre_max_r, a[i][1]);
            const int nx1 = max(x1, a[i][0]);
            const int nx2 = min({x2, pre_max_r, suf_min_r[i + 1]});
            updmx(ans, nx2 - nx1);
        }
    }
};
