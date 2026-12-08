#define all(x) (x).begin(), (x).end()
template <class T>
inline bool updmx(T &x, const T &y) { return x < y ? x = y, 1 : 0; }

using LL = long long;
using PLL = pair<LL, LL>;
#define x first
#define y second

// 基本运算符重载
constexpr PLL operator+(const PLL &a, const PLL &b) { return PLL{a.x + b.x, a.y + b.y}; }
constexpr PLL operator-(const PLL &a, const PLL &b) { return PLL{a.x - b.x, a.y - b.y}; }
constexpr PLL operator*(LL k, const PLL &a) { return PLL{k * a.x, k * a.y}; }
constexpr PLL operator*(const PLL &a, LL k) { return PLL{k * a.x, k * a.y}; }

constexpr LL dot(const PLL &a, const PLL &b) { // 内积
    return a.x * b.x + a.y * b.y;
}

constexpr LL cross(const PLL &a, const PLL &b) { // 叉积
    return a.x * b.y - b.x * a.y;
}

// 计算两个向量构成的平行四边形的面积
constexpr LL area(const PLL &a, const PLL &b, const PLL &c) {
    return cross(b - a, c - a);
}

constexpr bool cmpPLL(const PLL &A, const PLL &B) {
    if (A.y == B.y) return A.x < B.x;
    return A.y < B.y;
}

// counter-clockwise
vector<PLL> Andrew(vector<PLL> &a) {
    sort(all(a), cmpPLL);
    const int n = int(a.size());
    if (n <= 2) return a;
    vector<PLL> b = {a[0]};
#define sb (int)(b.size())
    for (int i = 1; i < n; ++i) {
        while (sb > 1 && area(b[sb - 2], b[sb - 1], a[i]) <= 0)
            b.pop_back();
        b.push_back(a[i]);
    }
    const int m = sb;
    for (int i = n - 2; i >= 0; --i) {
        while (sb > m && area(b[sb - 2], b[sb - 1], a[i]) <= 0)
            b.pop_back();
        b.push_back(a[i]);
    }
#undef sb
    b.pop_back();
    return b;
}

// counter-clockwise
vector<PLL> Minkowski(vector<PLL> a, vector<PLL> b) {
    // a=Andrew(a), b=Andrew(b);
    rotate(b.begin(), min_element(all(b), cmpPLL), b.end());
    vector<PLL> c{a[0] + b[0]};
    const int n = (int)a.size();
    const int m = (int)b.size();
    PLL al = a[0] - a[n - 1], bl = b[0] - b[m - 1];
    for (int i = 0; i + 1 < n; ++i) a[i] = a[i + 1] - a[i];
    for (int i = 0; i + 1 < m; ++i) b[i] = b[i + 1] - b[i];
    a[n - 1] = al, b[m - 1] = bl;
    c.resize(n + m + 1);
    merge(all(a), all(b), c.begin() + 1, [&](const PLL &x, const PLL &y) {
        return cross(x, y) > 0;
    });
    c.pop_back();
    for (int i = 1; i < (int)c.size(); ++i) c[i] = c[i] + c[i - 1];
    return c;
}

struct Main {
    int n;
    vector<vector<PLL>> a;
    void main() {
        cin >> n;
        a.assign(n, {});
        for (auto &v : a) {
            v.assign(3, {});
            for (int i = 0; i < 3; ++i) cin >> v[i].x >> v[i].y;
            v = Andrew(v);
        }
        vector<PLL> b = merge(0, n - 1);
        LL ans = 0;
        for (auto &p : b) updmx(ans, dot(p, p));
        cout << ans << "\n";
    }
    vector<PLL> merge(int l, int r) const {
        if (l == r) return a[l];
        int mid = (l + r) >> 1;
        return Minkowski(merge(l, mid), merge(mid + 1, r));
    }
};
