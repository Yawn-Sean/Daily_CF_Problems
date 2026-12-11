using LD = long double;
// eps不一定是越精度高越好！
constexpr LD eps = 1e-8; // 精度，可按需要增加至1e-12之类的(?)
constexpr LD pi = numbers::pi_v<LD>;
constexpr LD tau = pi * LD(2.);
constexpr int sign(LD x) { // 符号函数
    if (fabs(x) < eps) return 0;
    if (x < 0) return -1;
    return 1;
}
constexpr int dcmp(LD x, LD y) { // 比较函数
    if (fabs(x - y) < eps) return 0;
    if (x < y) return -1;
    return 1;
}

using PDD = pair<LD, LD>;
#define x first
#define y second

// 基本运算符重载
constexpr PDD operator+(const PDD &a, const PDD &b) { return PDD{a.x + b.x, a.y + b.y}; }
constexpr PDD operator-(const PDD &a, const PDD &b) { return PDD{a.x - b.x, a.y - b.y}; }
constexpr PDD operator*(LD k, const PDD &a) { return PDD{k * a.x, k * a.y}; }
constexpr PDD operator*(const PDD &a, LD k) { return PDD{k * a.x, k * a.y}; }
constexpr PDD operator/(const PDD &a, LD k) { return PDD{a.x / k, a.y / k}; }
constexpr bool operator==(const PDD &a, const PDD &b) {
    return !dcmp(a.x, b.x) && !dcmp(a.y, b.y);
}

constexpr LD dot(const PDD &a, const PDD &b) { // 内积
    return a.x * b.x + a.y * b.y;
}

constexpr LD cross(const PDD &a, const PDD &b) { // 叉积
    return a.x * b.y - b.x * a.y;
}

// A绕原点**顺时针**旋转angle（弧度制）
constexpr PDD rotate(const PDD &a, LD angle) {
    return PDD{a.x * cos(angle) + a.y * sin(angle),
               -a.x * sin(angle) + a.y * cos(angle)};
}

// 点在直线上的投影
constexpr PDD get_line_proj(const PDD &p, const PDD &a, const PDD &b) {
    PDD v = b - a;
    return a + v * (dot(v, p - a) / dot(v, v));
}

struct Main {
    int n;
    vector<PDD> a;
    LD ans = LD(0.);
    map<LD, int> mp;
    void main() {
        cin >> n;
        a.assign(n, {});
        for (auto &[x, y] : a) cin >> x >> y;
        if (n == 1) {
            cout << fixed << setprecision(12)
                 << (sqrt(dot(a[0], a[0])) * pi) << "\n";
            return;
        }
        for (int i = 0; i < n; ++i) {
            mp.clear();
            for (int j = 0; j < n; ++j) {
                if (i == j) continue;
                // 在 sep 这条线上, 恰好相等
                // [sep, sep + pi] 这个有向区间, a[i] < a[j]
                PDD sep = rotate(a[i] - a[j], pi / 2);
                LD l = atan2l(sep.y, sep.x);
                adjust(l);
                LD r = l + pi;
                dbg(i, j, l, r);
                if (dcmp(r, tau) != 1) {
                    ++mp[l];
                    --mp[r];
                } else {
                    ++mp[l];
                    --mp[tau];
                    adjust(r);
                    ++mp[LD(0.)];
                    --mp[r];
                }
            }
            LD last = LD(0.);
            int cnt = 0;
            const LD r = sqrtl(dot(a[i], a[i])) / LD(2.);
            dbg(i, mp);
            for (auto &[deg, diff] : mp) {
                if (cnt == (n - 1) / 2)
                    ans += r * (fmin(deg, pi) - last) * LD(2.);
                cnt += diff;
                assert(cnt >= 0);
                assert(cnt < n);
                last = deg;
                if (dcmp(last, pi) == 1) break;
            }
        }
        cout << fixed << setprecision(12) << ans << "\n";
    }
    void adjust(LD &x) const {
        while (sign(x) == -1) x += tau;
        while (dcmp(x, tau) == 1) x -= tau;
    }
};

/*
首先, 单个点的轨迹是圆弧的一部分
因为 n 很小, 所以可以暴力计算 n^2 个"交线", 然后对每个点模拟着扫一遍
得到每个点对应的角度区间后, 再去计算该点对应的弧长

注意特判 n=1 的情况, 此时就是圆
*/
