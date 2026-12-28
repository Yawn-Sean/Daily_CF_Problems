struct Main {
    void main() {
        LL n, x;
        cin >> n >> x;
        auto v = calc(n, x);
        if (v.size() == 1 && v[0] == -1)
            cout << "-1\n";
        else {
            cout << v.size() << "\n";
            for (auto i : v) cout << i << " ";
            cout << "\n";
        }
    }
    static vector<LL> calc(const LL n, const LL x) {
        if (!x) return {};
        LL mx = (1ll << bit_width((unsigned long long)n)) - 1;
        if (x > mx) return {-1};
        if (x == 1) return {1};
        int r = x % 4;
        if (n >= x - 1 && r == 3) return {x - 1};
        if (n >= x && r == 0) return {x};
        if (n >= x) return {x - 1, x};
        if (n >= x - 1 && r == 1) return {1, x - 1};
        LL p = (mx + 1) >> 1;
        auto v = calc(n, x - p);
        v.push_back(p);
        return v;
    }
};
