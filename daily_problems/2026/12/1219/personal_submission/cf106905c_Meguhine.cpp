template <int MOD = 998244353>
struct Main {
    static LL madd(LL x, const LL y) {
        if ((x += y) >= MOD) x -= MOD;
        return x;
    }
    static LL msub(LL x, const LL y) {
        if ((x -= y) < 0) x += MOD;
        return x;
    }
    int n, KK;
    vector<int> pre;
    void main() {
        read();
        cout << msub(calc(KK), calc(KK - 1)) << "\n";
    }
    void read() {
        cin >> n >> KK;
        pre.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) cin >> pre[i];
    }
    vector<int> a; // a 记录除了前缀之外, 还有哪些数没被访问
    vector<LL> mul_pre, mul_suf;
    LL calc(const int K) {
        if (K < 0) return 0;
        if (K == 0) return !is_sorted(all(pre));
        auto F = [&](const int x, const int sub) {
            return max(0, min(x + K, n) - sub);
        };
        LL res = 0;
        a.assign(n, 0);
        iota(all(a), 1);
        mul_pre.assign(n, 0);
        mul_suf.assign(n, 0);
        for (int i = 1; i < n; ++i) {
            const int m = n - i + 1;
            assert(int(a.size()) == m);
            mul_pre[0] = F(a[0], i);
            for (int j = 1; j < m; ++j) mul_pre[j] = mul_pre[j - 1] * F(a[j], i + j) % MOD;
            mul_suf[m - 1] = F(a[m - 1], i + m - 2);
            for (int j = m - 2; j >= 0; --j) mul_suf[j] = mul_suf[j + 1] * F(a[j], i + j - 1) % MOD;
            for (int j = 0; j < m; ++j) {
                if (a[j] >= pre[i]) break;
                if (i - a[j] > K) continue;
                LL tmp = 1;
                if (j - 1 >= 0) tmp = mul_pre[j - 1];
                if (j + 1 < m) tmp = tmp * mul_suf[j + 1] % MOD;
                res = madd(res, tmp);
            }
            if (i - pre[i] > K) break;
            for (auto it = a.begin();; ++it)
                if (*it == pre[i]) {
                    a.erase(it);
                    break;
                }
        }
        return res;
    }
};

/*
max{pos[x] - x} == max{i - a[i]} == K
对于这道题, 我们就采用 max{pos[x] - x}
我们枚举前缀, 然后对于剩下的数, 按 x 从小到大来考虑 pos[x] 可能的位置即可
i; x1 x2 ... xn
先假设 i 已经有数, x1~xn 没被放过去 (x1+K-i) (x2+K-i-1) ... (xn+K-i-(n-1))
假设 i 放的是 xj:
x1 ~ x_{j-1}: (x1+K-i) (x2+K-i-1) ... (x_{j-1}+K-i-(j-2))
x_{j+1} ~ xn: (x_{j+1}+K-i-(j-1)) ... (xn+K-i-(n-2))
维护前后缀即可
*/
