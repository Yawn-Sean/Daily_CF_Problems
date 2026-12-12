template <int N = int(1e6), int MOD = int(1e9 + 7)> // [1, N] is value range
struct Main {
    bitset<N + 1> notP;
    array<int, N + 1> mu;
    void init_sieve() {
        vector<int> prime;
        mu[1] = notP[1] = 1;
        for (int i = 2; i <= N; i++) {
            if (!notP[i]) {
                prime.push_back(i);
                mu[i] = -1;
            }
            for (const int p : prime) {
                if (i > N / p) break;
                int j = i * p;
                notP[j] = 1;
                if (i % p == 0) {
                    mu[j] = 0;
                    break;
                }
                mu[j] = -mu[i];
            }
        }
    }
    constexpr LL ksm(LL a, LL b) {
        LL r = 1;
        a %= MOD;
        while (b) {
            if (b & 1) r = r * a % MOD;
            a = a * a % MOD;
            b >>= 1;
        }
        return r;
    }
    array<LL, N + 1> fc, fc_inv, inv;
    void init_fc() {
        fc[0] = fc_inv[0] = 1, inv[0] = 0;
        for (int x = 1; x <= N; ++x) fc[x] = fc[x - 1] * x % MOD;
        fc_inv[N] = ksm(fc[N], MOD - 2);
        for (int x = N - 1; x >= 1; --x) fc_inv[x] = fc_inv[x + 1] * (x + 1) % MOD;
        for (int x = 1; x <= N; ++x) inv[x] = fc_inv[x] * fc[x - 1] % MOD;
    }
    Main() {
        init_fc();
        init_sieve();
    }
    int n;
    array<int, N + 1> cnt{}, cnt_g{};
    array<LL, N + 1> f;
    LL F(int m) const {
        assert(0 <= m && m <= n);
        return fc[n] * m % MOD * inv[n - m + 1] % MOD;
    }
    LL ans = 0;
    void main() {
        cin >> n;
        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x;
            ++cnt[x];
        }
        cnt_g[1] = n;
        for (int x = 2; x <= N; ++x) {
            for (int y = x; y <= N; y += x) cnt_g[x] += cnt[y];
        }
        for (int g = 1; g <= N; ++g) f[g] = F(cnt_g[g]);
        for (int g = 1; g <= N; ++g) {
            LL res = 0;
            for (int i = 1, x = g; x <= N; ++i, x += g) {
                res += mu[i] * f[x];
            }
            res %= MOD;
            if (res < 0) res += MOD;
            ans += res * g % MOD;
        }
        ans %= MOD;
        cout << ans << "\n";
    }
};

/*
考虑求 gcd 是 g 的倍数, 有多少的贡献, 然后容斥一下就可以得到 gcd == g 的贡献
现在考虑 gcd 是 g 的倍数的贡献
假设有 m 个数是 g 的倍数, (n-m) 个数不是 g 的倍数, 现在我们只要求方案数即可
令 f(p, q) := p 个 1, q 个 0, 全部 (p+q)! 的排列中, 有多少个前缀全是 1
f(m, n-m) = sum(i in [1, m] (m! / (m-i)! * (n-i)!))
= m! * sum(i in [1, m] ((n-i)! / (m-i)!))
= m! * (n-m)! * sum(i in [1, m] ((n-i)! / (m-i)! / (n-m)!))
= m! * (n-m)! * sum(i in [1, m] C(n-i, n-m))
= m! * (n-m)! * C(n, n-m+1)
= n! * m / (n-m+1)
*/
