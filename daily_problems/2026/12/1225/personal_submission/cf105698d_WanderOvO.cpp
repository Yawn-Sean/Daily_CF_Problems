#include <bits/stdc++.h>

using namespace std;

/*
我其实没学过笛卡尔树，但是感觉还是能做的
考虑 [l, r] 中的最大值，假设在 pos 位置
那么 [l, pos - 1] 和 [pos + 1, r] 的深度都得加 1
但如果这样模拟就爆了
 
笛卡尔树的区间有啥特点吗
深度有啥特点吗
考虑整个序列的话，怎么快速判断一个点的深度
就是看某个数被多少个区间统治了
如何判断某个数是否被另一个数统治？
 
 
需要离线吗？感觉好像没必要
注意到给了 8 秒，不会真是莫队 分块之类的吧
 
好像莫队真的能做
考虑先分块然后按照莫队的规则排序
假设现在 [l, r] 的答案已经算出来了，考虑如何算 [l, r + 1] 的答案
分情况讨论：
- p[r + 1] 是 [l, r + 1] 的最大值，那么 p[r + 1] 会让左边 [l, r] 深度都 + 1，自己深度是 0
- p[r + 1] 不是区间最大值，那么要维护一个单调栈，从栈顶到栈底递增
  栈里每个元素，都会让 p[r + 1] 的深度 + 1
  假设栈顶元素下标是 tp
  p[r + 1] 的话，会让 [tp + 1, r] 的深度 + 1
 
考虑如何算 [l + 1, r] 的答案
分情况讨论：
- p[l] 是 [l, r] 的最大值，那么 p[l] 的离开，会让左边 [l + 1, r] 的深度都 - 1
- p[l] 不是 [l, r] 的最大值，那么左端也要维护一个单调栈
  p[l] 的离开，会让单调栈里所有的元素少统治一个元素，所以总深度减少单调栈里的元素个数
  p[l] 的离开，还会让 [l + 1, tp - 1] 的元素的深度 - 1
 
好像做完了
不对，好像不能用单调栈
我们可以建一个跳跃表，维护每个数左边和右边第一个比自己大的数的位置
然后倍增预处理这个东西
这样的话，我们以已知 [l, r] 求 [l, r + 1] 的答案为例子
那就需要看 r + 1 往左至多能跳几步，还跳不出去 [l, r] 区间
这样就知道了这个单调结构的长度了

这样做又带根号又带 log，过不去。

还是按照奇偶块排序跑莫队，考虑怎么把每次移动时的倍增去掉

假设现在区间最大值的位置是 m，往右加一个 x
如果 p[x] > p[m]，那么原来的点深度都加 1，m 变成 x
否则，从 x 沿着左边第一个更大的数一直跳，最后一定能跳到 m
因为只要还在 m 右边，左边至少还有个 m 比自己大，不会跳过 m
设 dep_l[x] 为从 x 一直往左跳到 0 的步数
那么原来 jump_l(x, l) 的结果就是 dep_l[x] - dep_l[m]
所以这一步的贡献是 x - nxt_l[x] - 1 + dep_l[x] - dep_l[m]

如果这次往右挪一整段，最大值都没变呢？
前面几项只和 x 有关，直接前缀和，最后一项乘上移动距离即可
往左加同理

还有个问题，删掉的恰好是最大值，怎么知道新的最大值在哪？
考虑从 [cur_l, cur_r] 走到 [l, r]，先扩再缩
扩完是 [min(cur_l, l), max(cur_r, r)]
缩的部分倒过来看，就是从 [l, r] 扩到这个大区间
所以只要用 ST 表查一次目标区间的最大值，就可以把删除也当成添加来算
*/

typedef long long LL;

const int N = 1e6 + 10;

struct query {
    int l, r, id, blk;

    bool operator < (const query &b) const {
        if (blk != b.blk) {
            return blk < b.blk;
        }
        if (blk & 1) {
            return r > b.r;
        }
        return r < b.r;
    }
} qs[N];

int n, q, p[N], st[N], f[20][N];
int nxt_l[N], nxt_r[N], dep_l[N], dep_r[N];
LL sum_l[N], sum_r[N], ans[N];

inline int get_max(int l, int r) {
    int k = 31 - __builtin_clz(r - l + 1);
    int x = f[k][l], y = f[k][r - (1 << k) + 1];
    return p[x] > p[y] ? x : y;
}

void init() {
    int top = 0;
    st[0] = 0;
    for (int i = 1; i <= n; i++) {
        while (top && p[st[top]] < p[i]) {
            top--;
        }
        nxt_l[i] = st[top];
        st[++top] = i;
        dep_l[i] = top;
        sum_l[i] = sum_l[i - 1] + i - nxt_l[i] - 1 + dep_l[i];
    }

    top = 0;
    st[0] = n + 1;
    for (int i = n; i >= 1; i--) {
        while (top && p[st[top]] < p[i]) {
            top--;
        }
        nxt_r[i] = st[top];
        st[++top] = i;
        dep_r[i] = top;
        sum_r[i] = sum_r[i + 1] + nxt_r[i] - i - 1 + dep_r[i];
    }

    for (int i = 1; i <= n; i++) {
        f[0][i] = i;
    }
    for (int j = 1; (1 << j) <= n; j++) {
        for (int i = 1; i + (1 << j) - 1 <= n; i++) {
            int x = f[j - 1][i], y = f[j - 1][i + (1 << (j - 1))];
            f[j][i] = p[x] > p[y] ? x : y;
        }
    }
}

// 从 [l, r] 扩到 [to_l, to_r]，m 是扩之前最大值的位置
inline LL add(int l, int r, int m, int to_l, int to_r) {
    LL res = 0;
    if (l > to_l) {
        while (nxt_l[m] >= to_l) {
            int x = nxt_l[m];
            // 先加 [x + 1, l - 1]，再单独加新的最大值 x
            res += sum_r[x + 1] - sum_r[l] - 1LL * (l - x - 1) * dep_r[m];
            res += r - x;
            l = m = x;
        }
        res += sum_r[to_l] - sum_r[l] - 1LL * (l - to_l) * dep_r[m];
        l = to_l;
    }
    if (r < to_r) {
        while (nxt_r[m] <= to_r) {
            int x = nxt_r[m];
            res += sum_l[x - 1] - sum_l[r] - 1LL * (x - r - 1) * dep_l[m];
            res += x - l;
            r = m = x;
        }
        res += sum_l[to_r] - sum_l[r] - 1LL * (to_r - r) * dep_l[m];
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    cin >> n >> q;
    for (int i = 1; i <= n; i++) {
        cin >> p[i];
    }
    init();

    int block_size = max(1, (int)(n / sqrt((double)q)));
    for (int i = 1; i <= q; i++) {
        int l, r;
        cin >> l >> r;
        qs[i] = {l, r, i, (l - 1) / block_size};
    }
    sort(qs + 1, qs + q + 1);

    int cur_l = 1, cur_r = 1, cur_m = 1;
    LL cur_ans = 0;
    for (int i = 1; i <= q; i++) {
        int l = qs[i].l, r = qs[i].r;
        int m = get_max(l, r);
        int to_l = min(l, cur_l), to_r = max(r, cur_r);
        cur_ans += add(cur_l, cur_r, cur_m, to_l, to_r);
        cur_ans -= add(l, r, m, to_l, to_r);
        ans[qs[i].id] = cur_ans;
        cur_l = l;
        cur_r = r;
        cur_m = m;
    }

    for (int i = 1; i <= q; i++) {
        cout << ans[i] << "\n";
    }

    return 0;
}
