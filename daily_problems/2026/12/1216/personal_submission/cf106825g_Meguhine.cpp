struct Main {
    int n;
    vector<int> a;
    LL m;
    void main() {
        cin >> n;
        a.assign(n, 0);
        for (auto &x : a) cin >> x;
        cin >> m;
        const int a_mx = *max_element(a.begin(), a.end());
        if (m <= a_mx) return void(cout << "-1\n");
        int l = 0, r = a_mx, ans = -1;
        while (l <= r) {
            int mid = (l + r) >> 1;
            if (calc(mid) >= m) {
                ans = mid;
                l = mid + 1;
            } else
                r = mid - 1;
        }
        assert(ans != -1);
        cout << ans << "\n";
    }
    LL calc(int lim) const {
        LL res = lim; // a_mx 本身可以在 [0, lim-1] 都放
        for (auto x : a)
            if (x > lim) res += x - lim;
        return res;
    }
};
