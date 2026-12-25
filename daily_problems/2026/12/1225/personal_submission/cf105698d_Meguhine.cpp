struct Fenwick {
    static constexpr int lowbit(int x) { return x & (-x); }
    int n;
    vector<LL> a;
    Fenwick() {}
    Fenwick(int _n) { init(_n); }
    void init(int _n) {
        n = _n;
        a.assign(n + 1, 0);
    }
    void add(int p, LL x) {
        for (; p <= n; p += lowbit(p)) a[p] += x;
    }
    LL query(int p) const {
        LL res = 0;
        for (; p > 0; p -= lowbit(p)) res += a[p];
        return res;
    }
};

struct SegAddSegSum {
    int n;
    Fenwick B1, B2;
    SegAddSegSum() {}
    SegAddSegSum(int _n) { init(_n); }
    void init(int _n) {
        n = _n;
        B1.init(n);
        B2.init(n);
    }
    void add(int l, int r, LL v) {
        B1.add(l, v);
        B1.add(r + 1, -v);
        B2.add(l, v * l);
        B2.add(r + 1, -v * (r + 1));
    }
    LL prefix(int x) const {
        return B1.query(x) * (x + 1) - B2.query(x);
    }
    LL sum(int l, int r) const {
        return prefix(r) - prefix(l - 1);
    }
};

struct Main {
    int n, Q;
    vector<int> a;
    vector<ai3> qry;
    vector<int> L, R;
    vector<LL> ans;
    SegAddSegSum seg;
    void main() {
        read();
        work_L_R();
        work();
        for (auto &x : ans) cout << x << "\n";
    }
    void read() {
        cin >> n >> Q;
        a.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) cin >> a[i];
        qry.assign(Q, {});
        for (int i = 0; i < Q; ++i) {
            cin >> qry[i][0] >> qry[i][1];
            qry[i][2] = i;
        }
    }
    void work_L_R() {
        vector<int> stk;
        stk.reserve(n);
        L.assign(n + 1, 1);
        for (int i = 1; i <= n; ++i) {
            while (stk.size() && a[i] > a[stk.back()]) stk.pop_back();
            if (stk.size()) L[i] = stk.back() + 1;
            stk.push_back(i);
        }
        stk.clear();
        R.assign(n + 1, n);
        for (int i = n; i > 0; --i) {
            while (stk.size() && a[i] > a[stk.back()]) stk.pop_back();
            if (stk.size()) R[i] = stk.back() - 1;
            stk.push_back(i);
        }
#ifdef LOCAL
        dbg(a | views::drop(1));
        dbg(L | views::drop(1));
        dbg(R | views::drop(1));
#endif
    }
    void work() {
        ans.assign(Q, 0);
        // sort by r up, work with [L[i], i-1]
        sort(all(qry), [&](const ai3 &x, const ai3 &y) -> bool {
            return x[1] < y[1];
        });
        seg.init(n);
        for (int j = 0, i = 1; i <= n; ++i) {
            seg.add(L[i], i - 1, 1);
            while (j < Q && qry[j][1] == i) {
                ans[qry[j][2]] += seg.sum(qry[j][0], i);
                ++j;
            }
        }
        // sort by l down, work with [i+1, R[i]]
        sort(all(qry), [&](const ai3 &x, const ai3 &y) -> bool {
            return x[0] > y[0];
        });
        seg.init(n);
        for (int j = 0, i = n; i > 0; --i) {
            seg.add(i + 1, R[i], 1);
            while (j < Q && qry[j][0] == i) {
                ans[qry[j][2]] += seg.sum(i, qry[j][1]);
                ++j;
            }
        }
    }
};
