constexpr int N = 2505;
constexpr int sqrt_N = 50;
static_assert(sqrt_N * sqrt_N <= N && (sqrt_N + 1) * (sqrt_N + 1) > N);

constexpr int M = []() -> int {
    int cnt = 0;
    for (int x = 2; x <= sqrt_N; ++x) {
        bool ok = 1;
        for (int i = 2; ok && i * i <= x; ++i)
            if (x % i == 0) ok = 0;
        cnt += ok;
    }
    return cnt;
}();
static_assert(M == 15);

constexpr array<int, M> prime = []() {
    array<int, M> p;
    int tot = 0;
    for (int x = 2; x <= sqrt_N; ++x) {
        bool ok = 1;
        for (int i = 2; ok && i * i <= x; ++i)
            if (x % i == 0) ok = 0;
        if (ok) p[tot++] = x;
    }
    return p;
}();

constexpr array<int, N> prime_biggest = []() {
    array<int, N> prime_biggest;
    prime_biggest[0] = prime_biggest[1] = 0;
    for (int X = 2; X < N; ++X) {
        int x = X, mx = 0;
        for (auto p : prime) {
            if (x % p == 0) {
                mx = p;
                while (x % p == 0) x /= p;
            }
        }
        if (x > mx) mx = x;
        prime_biggest[X] = mx;
    }
    return prime_biggest;
}();

array<bitset<N>, M> vis_prime;
array<bitset<N>, 1 << M> vis;
const bool __init_vis = []() -> bool {
    for (int i = 0; i < M; ++i) {
        vis_prime[i].reset();
        const int p = prime[i];
        for (int x = 1; x < N; ++x)
            if (x % p == 0) vis_prime[i].set(x);
    }
    for (int s = 0; s < (1 << M); ++s) {
        vis[s].reset();
        for (int i = 0; i < M; ++i)
            if (s >> i & 1) vis[s] |= vis_prime[i];
    }
    return 1;
}();

using LD = long double;
array<LD, N> lg_v;
const bool __init_lg_v = []() -> bool {
    for (int x = 1; x < N; ++x) lg_v[x] = log10l(x);
    return 1;
}();

bitset<N> flag;
struct Main {
    int n;
    vector<int> a;
    void main() {
        cin >> n;
        a.assign(n, 0);
        for (auto &x : a) cin >> x;
        LD mn = LD(1000.);
        int s_mn = -1;
        for (int s = 0; s < (1 << M); ++s) {
            flag.reset();
            LD res = LD(0.);
            for (int i = 0; i < M; ++i)
                if (s >> i & 1) res += lg_v[prime[i]];
            for (auto x : a)
                if (!vis[s][x]) {
                    const int y = prime_biggest[x];
                    if (!flag[y]) {
                        res += lg_v[y];
                        flag.set(y);
                    }
                }
            if (res < mn) mn = res, s_mn = s;
        }
        LD ans = LD(1.);
        for (int i = 0; i < M; ++i)
            if (s_mn >> i & 1) ans *= prime[i];
        flag.reset();
        for (auto x : a)
            if (!vis[s_mn][x]) {
                const int y = prime_biggest[x];
                if (!flag[y]) {
                    ans *= y;
                    flag.set(y);
                }
            }
        cout << scientific << setprecision(12) << ans << "\n";
    }
};
