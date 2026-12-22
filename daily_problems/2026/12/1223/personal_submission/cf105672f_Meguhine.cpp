struct Main {
    static constexpr int lowbit(int x) { return x & (-x); }
    int n;
    vector<LL> s;
    LL base = 0, extra = 0;
    void main() {
        read();
        work_base();
        work_extra();
        cout << (base + extra) << "\n";
    }
    void read() {
        int m;
        cin >> n >> m;
        s.assign(n + 1, 0);
        for (int x, i = 1; i <= n; ++i) {
            cin >> x;
            s[i] = s[i - 1] + (x - m);
        }
    }
    void work_base() {
        vector<LL> b = s;
        sortuniq(b);
        const int m = int(b.size());
        vector<LL> fen(m + 1, 0);
        for (int i = 0; i <= n; ++i) {
            const int d = int(lower_bound(all(b), s[i]) - b.begin()) + 1;
            for (int x = d; x > 0; x -= lowbit(x)) base += fen[x];
            for (int x = d; x <= m; x += lowbit(x)) ++fen[x];
        }
    }
    void work_extra() {
        map<LL, int> cnt_pre, cnt_suf;
        LL cur = 0;
        for (int i = 0; i <= n; ++i) ++cnt_pre[s[i]];
        for (int i = n; i > 0; --i) {
            {
                auto it = cnt_suf.find(s[i]);
                if (it != cnt_suf.end()) cur -= it->second;
            }
            --cnt_pre[s[i]];
            ++cnt_suf[s[i] + 1];
            {
                auto it = cnt_pre.find(s[i] + 1);
                if (it != cnt_pre.end()) cur += it->second;
            }
            updmx(extra, cur);
        }
    }
};
