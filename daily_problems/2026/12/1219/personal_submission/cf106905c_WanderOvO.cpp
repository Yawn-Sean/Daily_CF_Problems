#include <bits/stdc++.h>

using namespace std;

/*
注意到 n 和 k 都是 2000，且是计数题，可能可以考虑 DP

3 2 1 5 4
进行一趟排序后得到
2 1 3 4 5

3 2 1 4 6 5
2 1 3 4 5 6

只要一个数右边还有比自己小的数，就得多来一趟排序
但值得注意的是，一趟排序未必能让这个数右边不再有比自己小的数
什么时候能一趟就让这个数到该去的位置，什么时候一次到不了呢？
如果某个数 v 本来就是最大的，那么它一次冒泡肯定能到该到的位置
如果是类似于 5 4 3 8 7 6 这种的，一趟之后变成
4 3 5 7 6 8
观察到一些事情
是不是要考虑降序的段的长度呢？
我们显然可以把一个序列划分成若干个降序段
一个长度为 len 的降序段，显然需要 len - 1 趟才能变得升序
如果段与段之间不会影响的话，那么就是看降序段长度最长的是多少了
可惜并没有那么简单，他们会互相影响的
现在有一个问题，就是两个挨着的降序段，有没有可能排序过程中接起来了呢？
考虑 10 6 2 8 7 3 
6 2 8 7 3 10
发现 10 不只是 10 6 2 这段的末尾，它甚至因为过大，还会到 8 7 3 的末尾
8 7 3 本来独立的时候应该 8 到最后的，但是因为有 10 所以没搞成
2 6 7 3 8 10
2 6 3 7 8 10
2 3 6 7 8 10

我们能发现一个规律
假设目前还没有排好序的最大值是 v
那么 v 以及 v 右边的部分，相当于只把 v 移动到末尾，而中间这些不变
v 左边的话，需要先找 v 左边最大的满足比下一个数大的数是谁

好像对冒泡排序的认识不够好
其实冒泡排序的趟数，是看左边有多少个比自己大的数
假设对于 i 来说有 c[i] 个，每趟有且只有一个能被挪到 i 右边
所以其实趟数就是 max(c[i])

后边好像就好做了
我们考虑钦定从第 i 个位置开始，字典序严格小于给定的 p，然后算恰好需要 k 趟的有多少排列
可以先算出来目前这个前缀 a[1...i - 1] 的 max(c) 是多少
那么会有三种情况：
- max(c) > k，说明已经非法了，不用算了
- max(c) < k
- max(c) = k
是不是需要枚举 i 位置到底填啥呢？从没用过的且小于 p[i] 的数里面找
关键是再后边怎么填，才能保证恰好 k 趟能排完
注意到一个事情，对于后边的数来说，在算他们的左边比自己大的数的个数时，可以分两部分算
一部分是 1 到 i 位置的，这个是已经确定有多少个的
另一个部分是他们内部自己又形成的
哎，真的有必要枚举 i 位置到底是啥吗
算了，先枚举吧，得到一个三次方的做法之后再说
假设已经枚举了从第 i 个位置开始不一样，且第 i 个位置具体填啥也枚举了
那么现在可以用 O(n) 的时间算一下剩下的数左边已经确定的部分有多少比自己大的
如果有 > k 的就寄了
如果都 <= k，就得保证不能爆 k，并且恰好有 k
其实可以算 <= k 和 <= k - 1 的，相减一下，就是恰好为 k 的
即算左边所有的数的都 <= k 的方案数，和都 <= k - 1 的方案数

考虑从大到小考虑后边的数的位置，这样每个数插入时，比自己大的数都插进去了
假设考虑到某个数了，它左边除去前 i 个固定的，还可以至多有 cnt 个比自己大的
就可以插空乘积了
假设后边那部分已经有 c 个更大的数插进去了，那就有 c + 1 个空可以插
我们插当前数的方案数就是 min(c + 1, cnt + 1)
对 k 和 k - 1 各做一遍，相减
所以就有了一个 O(n^3) 的做法了，或者可能再多一个 log

注意到枚举 i 位置的数，只对更小的数的乘积贡献有影响，所以可以前后缀预处理优化
*/


typedef long long LL;

const int N = 2010;
const int MOD = 998244353;

int n, k;
int p[N];
bool used[N];

int pref_greater[N]; // 已钦定前缀中，比 x 大的数的个数
int u[N], a_val[N], b_val[N];
LL pref_b[N], suff_a[N];

LL calc(int K) {
    if (K < 0) return 0;

    for (int i = 1; i <= n; i++) {
        used[i] = false;
    }

    int prefix_max = 0;
    LL res = 0;

    for (int i = 1; i <= n; i++) {
        if (prefix_max > K) break;

        int greater = 0;
        for (int x = n; x >= 1; x--) {
            pref_greater[x] = greater;
            if (used[x]) greater++;
        }

        int m = 0;
        for (int x = 1; x <= n; x++) {
            if (used[x]) continue;

            u[m] = x;

            int ug = (n - x) - pref_greater[x];

            int lim = K - pref_greater[x];

            int a = 0, b = 0;

            // v < x
            if (lim >= 0) {
                a = min(ug + 1, lim + 1);
            }

            // v > x
            if (lim > 0) {
                b = min(ug, lim);
            }

            a_val[m] = a;
            b_val[m] = b;
            m++;
        }

        pref_b[0] = 1;
        for (int t = 0; t < m; t++) {
            pref_b[t + 1] = pref_b[t] * b_val[t] % MOD;
        }

        suff_a[m] = 1;
        for (int t = m - 1; t >= 0; t--) {
            suff_a[t] = suff_a[t + 1] * a_val[t] % MOD;
        }

        for (int t = 0; t < m; t++) {
            int v = u[t];

            if (v < p[i] && pref_greater[v] <= K) {
                res = (res + pref_b[t] * suff_a[t + 1]) % MOD;
            }
        }

        int c = pref_greater[p[i]];
        if (c > prefix_max) prefix_max = c;
        used[p[i]] = true;
    }

    return res;
}

void solve() {
    cin >> n >> k;

    for (int i = 1; i <= n; i++) {
        cin >> p[i];
    }

    LL ans = (calc(k) - calc(k - 1)) % MOD;
    if (ans < 0) ans += MOD;

    cout << ans << '\n';
}

int main() {
    #ifdef LOCAL_TEST
    freopen("in.txt", "r", stdin);
    freopen("out.txt", "w", stdout);
    #endif

    ios::sync_with_stdio(false);
    cin.tie(0);

    int T = 1;
    cin >> T;
    while (T--) {
        solve();
    }

    return 0;
}
