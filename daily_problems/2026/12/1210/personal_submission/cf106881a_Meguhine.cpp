struct Main {
    int n;
    LL m;
    vector<LL> a;
    void main() {
        cin >> n >> m;
        a.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) cin >> a[i];
        int idx_inf = 0;
        for (int i = 1; i <= n; ++i) {
            if ((a[i] - a[i - 1]) * 2 >= m) break;
            idx_inf = i;
        }
        LL f = (a[n] - a[idx_inf]) * 2;
        if (f > m) return void(cout << "impossible\n");
        if (idx_inf == 0) return output(f);
        for (int i = idx_inf - 1; i >= 0; --i) {
            // f 表示到达 (i+1) 后, 连带着仓库的粮食
            // 一共至少需要 f 的粮食才能从 (i+1) 跑到终点再跑回 (i+1)
            const LL d = a[i + 1] - a[i];
            LL stock = max(f + d * 2 - m, 0ll);
            LL add_once = m - d * 2;
            LL cnt = (stock - 1) / add_once + 1;
            if (stock == 0) cnt = 0;
            f += (cnt + 1) * d * 2;
            if (f > LL(1e9)) break;
        }
        output(f);
    }
    void output(const LL x) const {
        if (x > LL(1e9))
            cout << "many\n";
        else
            cout << x << "\n";
    }
};
