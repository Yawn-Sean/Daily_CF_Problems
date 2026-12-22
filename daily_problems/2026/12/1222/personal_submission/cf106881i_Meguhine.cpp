using i128 = __int128_t;
struct Frac {
    LL p, q;
    constexpr friend bool operator<(const Frac &x, const Frac &y) { return i128(x.p) * y.q < i128(y.p) * x.q; }
};
static_assert(Frac{0, 1} < Frac{1, 1});
static_assert(Frac{9, 2} < Frac{5, 1});
struct VV { // Vec2D
    LL x, y;
    constexpr friend VV operator-(const VV &p, const VV &q) { return VV{p.x - q.x, p.y - q.y}; }
    constexpr friend LL operator*(const VV &p, const VV &q) { return p.x * q.y - q.x * p.y; }
};
struct Main {
    int n;
    vector<int> a, ans;
    vector<Frac> g; // f 和 g 共用, g[x] := f[x] + x
    void main() {
        read();
        work_g();
        work_ans();
        for (int i = 1; i <= n; ++i) cout << ans[i] << " \n"[i == n];
    }
    void read() {
        cin >> n;
        a.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) cin >> a[i];
    }
    void work_g() {
        vector<int> o(n + 1, 0);
        for (int i = 1; i <= n; ++i) o[i] = a[i] + (n - i);
        vector<LL> s(n + 1, 0);
        for (int i = 1; i <= n; ++i) s[i] = s[i - 1] + o[i];
        dbg(s);
        auto P = [&](const int x) { return VV{x, s[x]}; };
        vector<int> stk{0};
        g.assign(n + 1, {});
        g[0] = Frac{0, 1};
        for (int i = 1; i <= n; ++i) {
            while (stk.size() >= 2) {
                const int j = stk.end()[-1];
                const int k = stk.end()[-2];
                if ((P(j) - P(k)) * (P(i) - P(k)) <= 0)
                    stk.pop_back();
                else
                    break;
            }
            const int j = stk.back();
            stk.push_back(i);
            g[i] = Frac{(1ll * (i - j) * i + s[i] - s[j]), i - j};
            dbg(i, j, g[i].p, g[i].q);
        }
        assert(is_sorted(all(g)));
    }
    void work_ans() {
        ans.assign(n + 1, 0);
        for (int x = 0, I = 1; I <= n; ++I) {
            const int X = a[I] + (n - 1) + n;
            while (x <= n && !(Frac{X, 1} < g[x])) ++x;
            dbg(I, X, x);
            ans[I] = n - (x - 1) + 1;
        }
    }
};
