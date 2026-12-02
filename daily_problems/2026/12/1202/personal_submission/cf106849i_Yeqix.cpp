#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128_t;
namespace rgs = ranges;

constexpr i64 inf = 1e12;

template <class Info, class Tag>
struct LazySegmentTree {
    int n;
    vector<Info> info;
    vector<Tag> tag;
    LazySegmentTree() : n(0) {}
    LazySegmentTree(int n_, Info v_ = Info(0)) { init(n_, v_); }
    template <class T>
    LazySegmentTree(vector<T> init_) {
        init(init_);
    }
    void init(int n_, Info v_ = Info()) { init(vector(n_, v_)); }
    template <class T>
    void init(vector<T> init_) {
        n = init_.size();
        info.assign(4 << __lg(n), Info());
        tag.assign(4 << __lg(n), Tag());
        function<void(int, int, int)> build = [&](int p, int l, int r) {
            if (r - l == 1) {
                info[p] = init_[l];
                return;
            }
            int m = (l + r) / 2;
            build(2 * p, l, m);
            build(2 * p + 1, m, r);
            pull(p);
        };
        build(1, 0, n);
    }
    void pull(int p) { info[p] = info[2 * p] + info[2 * p + 1]; }
    void apply(int p, const Tag& v) {
        info[p].apply(v);
        tag[p].apply(v);
    }
    void push(int p) {
        apply(2 * p, tag[p]);
        apply(2 * p + 1, tag[p]);
        tag[p] = Tag();
    }
    void modify(int p, int l, int r, int x, const Info& v) {
        if (r - l == 1) {
            info[p] = v;
            return;
        }
        int m = (l + r) / 2;
        push(p);
        if (x < m) {
            modify(2 * p, l, m, x, v);
        } else {
            modify(2 * p + 1, m, r, x, v);
        }
        pull(p);
    }
    void modify(int p, const Info& v) { modify(1, 0, n, p, v); }
    Info rangeQuery(int p, int l, int r, int x, int y) {
        if (l >= y || r <= x) {
            return Info();
        }
        if (l >= x && r <= y) {
            return info[p];
        }
        int m = (l + r) / 2;
        push(p);
        return rangeQuery(2 * p, l, m, x, y) + rangeQuery(2 * p + 1, m, r, x, y);
    }
    Info rangeQuery(int l, int r) { return rangeQuery(1, 0, n, l, r); }
    void rangeApply(int p, int l, int r, int x, int y, const Tag& v) {
        if (l >= y || r <= x) {
            return;
        }
        if (l >= x && r <= y) {
            apply(p, v);
            return;
        }
        int m = (l + r) / 2;
        push(p);
        rangeApply(2 * p, l, m, x, y, v);
        rangeApply(2 * p + 1, m, r, x, y, v);
        pull(p);
    }
    void rangeApply(int l, int r, const Tag& v) { return rangeApply(1, 0, n, l, r, v); }
};

struct Tag {
    i64 lazy;

    Tag() : lazy(-1) {}
    Tag(i64 v) : lazy(v) {}

    void apply(const Tag& t) {
        if (t.lazy != -1) {
            lazy = t.lazy;
        }
    }
};

struct Info {
    i64 val;

    Info() : val(0) {}
    Info(i64 v) : val(v) {}

    void apply(const Tag& t) {
        if (t.lazy != -1) {
            val = t.lazy;
        }
    }
};

Info operator+(const Info& a, const Info& b) {
    Info res;
    res.val = a.val;
    if (b.val) {
        res.val = b.val;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<array<i64, 5>> f(n + 1);
    vector<i64> px, py;
    for (int i = 1; i <= n; i++) {
        auto& [a1, b1, a2, b2, id] = f[i];
        cin >> a1 >> b1 >> a2 >> b2;
        px.push_back(a1), px.push_back(a2), px.push_back(a2 + 1);
        py.push_back(b1), py.push_back(b2);
        id = i;
    }

    f[0] = {-inf, -inf, inf, inf, 0};

    int q;
    cin >> q;
    vector<array<i64, 4>> query(q + 1);
    for (int i = 1; i <= q; i++) {
        auto& [x, y, r, id] = query[i];
        cin >> x >> y >> r;
        id = i + n;
        px.push_back(x), py.push_back(y);
    }

    rgs::sort(px), rgs::sort(py);
    px.erase(unique(px.begin(), px.end()), px.end());
    py.erase(unique(py.begin(), py.end()), py.end());

    auto getx = [&](i64 x) -> int { return rgs::lower_bound(px, x) - px.begin(); };
    auto gety = [&](i64 y) -> int { return rgs::lower_bound(py, y) - py.begin(); };

    int mx = px.size(), my = py.size();
    vector<vector<array<i64, 3>>> add(mx + 1), del(mx + 1), ret(mx + 1);
    for (int i = 1; i <= n; i++) {
        auto [a1, b1, a2, b2, id] = f[i];
        a1 = getx(a1), a2 = getx(a2), b1 = gety(b1), b2 = gety(b2);
        add[a1].push_back({b1, b2, id});
        del[a2].push_back({b1, b2, id});
    }

    vector<vector<array<i64, 2>>> rq(mx + 1);
    for (int i = 1; i <= q; i++) {
        auto [x, y, r, id] = query[i];
        rq[getx(x)].push_back({gety(y), id});
    }

    vector<vector<int>> dp(21, vector<int>(n + q + 1));
    LazySegmentTree<Info, Tag> st(my);
    for (int i = 0; i < mx; i++) {
        for (const auto& [l, r, id] : ret[i]) {
            st.rangeApply(l, r + 1, Tag(id));
        }
        for (const auto [l, r, id] : add[i]) {
            int fa = st.rangeQuery(l, r + 1).val;
            dp[0][id] = fa;
            if (fa) {
                auto [a1, b1, a2, b2, id2] = f[id];
                auto [pa1, pb1, pa2, pb2, pid2] = f[fa];
                ret[getx(a2 + 1)].push_back({gety(b1), gety(b2), fa});
            }
            st.rangeApply(l, r + 1, Tag(id));
        }

        for (const auto& [v, id] : rq[i]) {
            int fa = st.rangeQuery(v, v + 1).val;
            dp[0][id] = fa;
        }

        for (const auto& [l, r, id] : del[i]) {
            st.rangeApply(l, r + 1, Tag(0));
        }
    }

    auto check = [&](int i, int j) -> int {
        auto [a1, b1, a2, b2, id] = f[i];
        auto [x, y, r, id2] = query[j];

        return (a1 <= x - r && x + r <= a2 && b1 <= y - r && y + r <= b2);
    };

    for (int i = 1; i <= 20; i++) {
        for (int j = 1; j <= n + q; j++) {
            dp[i][j] = dp[i - 1][dp[i - 1][j]];
        }
    }

    for (int i = 1; i <= q; i++) {
        auto [x, y, r, id] = query[i];
        int ans = 0;
        if (check(dp[0][id], i)) {
            ans = dp[0][id];
        } else {
            int now = id;
            for (int j = 20; j >= 0; j--) {
                if (check(dp[j][now], i)) {
                    continue;
                }
                now = dp[j][now];
            }
            ans = dp[0][now];
        }
        if (!ans) {
            cout << "*\n";
        } else {
            cout << ans << "\n";
        }
    }
    return 0;
}