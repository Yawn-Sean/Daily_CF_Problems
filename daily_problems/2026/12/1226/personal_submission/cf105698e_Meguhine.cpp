struct Main {
    static constexpr int B = 20;
    int n;
    vector<int> p, fa, z;
    unordered_set<LL> mp;
    void main() {
        read();
        work_dsu();
        work_z_func();
        work_z_adjust();
        for (auto x : z) cout << x << " ";
        cout << "\n";
    }
    void read() {
        cin >> n;
        p.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) cin >> p[i];
    }
    int get(int x) {
        while (x != fa[x]) x = fa[x] = fa[fa[x]];
        return x;
    }
    void work_dsu() { // 模拟一遍 z 函数, 求出 == 和 != 关系
        fa.assign(n + 1, 0);
        iota(all(fa), 0);
        vector<int> o(n, 0);
        vector<ai2> neq;
        for (int i = 1, l = 0, r = 0; i < n; ++i) {
            if (i <= r && o[i - l] < r - i + 1)
                o[i] = o[i - l];
            else {
                o[i] = max(0, r - i + 1);
                while (i + o[i] < n && o[i] < p[i + 1]) {
                    fa[get(1 + i + o[i])] = get(1 + o[i]);
                    ++o[i];
                }
                if (i + o[i] < n) neq.push_back({1 + o[i], 1 + i + o[i]});
            }
            if (i + o[i] - 1 > r) l = i, r = i + o[i] - 1;
        }
        o[0] = n;
#ifdef LOCAL
        dbg(o);
        o.insert(o.begin(), 0);
        assert(o == p);
#endif
        mp.reserve(n * 2);
        for (auto [i, j] : neq) {
            i = get(i), j = get(j);
            if (i > j) swap(i, j);
            mp.insert(LL(i) << B | j);
        }
    }
    int cmp(int i, int j) { // 1:== | 0:!= | -1:?
        if (i > n || j > n) return 0;
        i = get(i), j = get(j);
        if (i == j) return 1;
        if (i > j) swap(i, j);
        if (mp.find(LL(i) << B | j) != mp.end()) return 0;
        return -1;
    }
    void work_z_func() { // 从模板改的, 比较懒得懒
        const int m = n - 1;
        z.assign(m, 0);
        for (int i = 1, l = 0, r = 0; i < m; ++i) {
            if (i <= r && z[i - l] < r - i + 1)
                z[i] = z[i - l];
            else {
                z[i] = max(0, r - i + 1);
                while (i + z[i] < m && cmp(2 + z[i], 2 + i + z[i]) == 1) ++z[i];
            }
            if (i + z[i] - 1 > r) l = i, r = i + z[i] - 1;
        }
        z[0] = m;
    }
    void work_z_adjust() {
        const int m = n - 1;
        for (int i = 1; i < m; ++i) {
#ifdef LOCAL
            int _i = 2 + z[i], _j = 2 + i + z[i];
            dbg(i, z[i], _i, _j);
#endif
            if (cmp(2 + z[i], 2 + i + z[i]) == -1) z[i] = -1;
        }
    }
};
