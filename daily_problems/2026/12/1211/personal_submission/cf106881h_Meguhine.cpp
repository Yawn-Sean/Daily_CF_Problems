namespace ST_C { // Sparse Table Constant
    constexpr int N = int(2e5) + 5;
    int Logn[N];
    const bool init = []() -> bool {
        Logn[1] = 0, Logn[2] = 1;
        for (int i = 3; i < N; i++) Logn[i] = Logn[i / 2] + 1;
        return 1;
    }();
} // namespace ST_C
template <class T, auto op>
struct ST {
    using VT = vector<T>;
    vector<VT> a;
    ST() {}
    ST(const VT &v, int n) { init(v, n); } // v is 1-index
    void init(const VT &v, int n) {
        int mx_l = ST_C::Logn[n] + 1; // max log
        a.assign(mx_l, VT(n + 1, 0));
        for (int i = 1; i <= n; ++i) a[0][i] = v[i];
        for (int j = 1; j < mx_l; ++j) {
            int p = 1 << (j - 1);
            for (int i = 1; i + p <= n; ++i)
                a[j][i] = op(a[j - 1][i], a[j - 1][i + p]);
        }
    }
    T query(int l, int r) const {
        int lt = r - l + 1;
        int p = ST_C::Logn[lt];
        return op(a[p][l], a[p][r - (1 << p) + 1]);
    }
};

struct Main {
    static int op_max(const int x, const int y) { return x > y ? x : y; }
    int n;
    vector<int> a;
    ST<int, op_max> st;
    vector<vector<LL>> pre;
    void main() {
        // read
        cin >> n;
        a.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) cin >> a[i];
        // init
        st.init(a, n);
        init_pre();
        // work
        int Q;
        cin >> Q;
        while (Q--) {
            int l, r;
            cin >> l >> r;
            cout << work(l, r) << "\n";
        }
    }
    void init_pre() {
        int mx_l = ST_C::Logn[n] + 1; // max log
        pre.assign(mx_l, vector<LL>(n + 1, 0));
        for (int p = 0; p < mx_l; ++p) {
            const int len = 1 << (p + 1); // 这里的 len 是两段的长度
            for (int i = 1, j = len; j <= n; ++i, ++j) {
                pre[p][i] = st.query(i, j);
                if (i > len) pre[p][i] += pre[p][i - len];
            }
        }
    }
    LL work(int l, int r) {
        if (l == r) return a[l];
        LL res = 0;
        int i_len = 0; // len := (1<<i_len) 指的是标准段一段的长度
        int p = -1, q = a[l++]; // 开头的两段的 max, -1 代表没有
        while (l <= r) {
            const int len = 1 << i_len;
            assert(q != -1);
            if (p != -1) {
                updmx(q, p);
                res += q;
                p = -1;
            } else {
                assert(l + len - 1 <= r);
                updmx(q, st.query(l, l + len - 1));
                res += q;
                l += len;
            }
            if (l > r) break;
            {
                const int tot_len = r - l + 1;
                assert(tot_len % len == 0);
                const int m = tot_len / len;
                if (m & 1) {
                    p = st.query(r - len + 1, r);
                    r -= len;
                }
            }
            if (l <= r) {
                const int tot_len = r - l + 1;
                assert(tot_len % len == 0);
                const int m = tot_len / len;
                assert(m % 2 == 0);
                res += pre[i_len][r - len * 2 + 1];
                const int ll = l - len * 2;
                if (ll >= 1) res -= pre[i_len][ll];
            }
            ++i_len;
        }
        if (p != -1) res += max(p, q);
        return res;
    }
};

/*
哎, 这个题感觉很难描述, 理解题意之后暴力模拟就可以了
*/
