struct Main {
    int n;
    unordered_map<int, int> a;
    void main() {
        cin >> n;
        for (int i = 1; i <= n; ++i) {
            int x;
            cin >> x;
            a[x] = i;
        }
        // 单独的 0
        if (a[0]) return void(cout << "1 " << a[0] << "\n");
        // 特判 n == 1 的情况
        if (n == 1) return void(cout << "-1\n");
        // x 和 (-x)
        for (int x = 1; x <= n; ++x)
            if (a[x] && a[-x]) return void(cout << "2 " << a[x] << " " << a[-x] << "\n");
        // 现在绝对值 1 ~ n 各出现了一次
        // 先钦定 1 的符号为正
        if (a[-1]) {
            unordered_map<int, int> b;
            for (auto [x, i] : a) b[-x] = i;
            swap(a, b);
        }
        // 1, x 和 -(x+1)
        assert(a[1] && (!a[-1]));
        for (int x = 2; x < n; ++x)
            if (a[x] && a[-x - 1])
                return void(cout << "3 " << a[1] << " " << a[x] << " " << a[-x - 1] << "\n");
        // 现在只剩下两种情况
        // 1 2 3 4 ... n, 无解
        // 1 -2 -3 ... -x x+1 x+2 ... n
        if (a[2]) return void(cout << "-1\n");
        assert(a[1] && a[-2]);
        for (int x = n - 1; x > 2; --x)
            if (a[-x] && a[x + 1])
                return void(cout << "4 " << a[1] << " " << a[-2] << " " << a[-x] << " " << a[x + 1] << "\n");
        cout << "-1\n";
    }
};
