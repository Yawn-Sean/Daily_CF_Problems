#include <bits/stdc++.h>

using namespace std;

/*
一共有 2 个坏的和 n - 2 个好的
有两个坏的都没猜对，有一个好的全猜对了，剩下的好的都恰好猜对一个
问有多少种坏人的组合是能符合这些猜的情况的

笨方法的话，需要枚举谁是那个猜对了两个的好人
然后，需要快速看是否恰好有两个人完全没猜对
最后，需要看其他的是否都恰好猜对了一个
注意到如果其他的还有全猜中的，说明 (a[i], b[i]) 元组有重复
所以重复的一定不是那个全猜对的好的
O(n^2) 必然是可以做的，但是如何加速？

我感觉，是不是应该考察每个数字被选中的次数？
假如我钦定 a[i] 和 b[i] 是坏的
那么 a[i] 被覆盖的次数 + b[i] 被覆盖的次数，满足条件的话应该 = n - 1
其实就是第 i 个好人命中了 2 次，其他的 n - 3 个好人各命中了一次
我们事先钦定 (a[i], b[i]) 不能重复，重复了他就不能是那个猜对两个的好的，就不会出现别的都命中的情况
那么剩下的两个人肯定就是坏人都没猜中的

漏了一个检查，就是说 a[i] 和 b[i]，互相都没猜中对方
之前只能说明分布确实是 1 个人猜中 2 个，n - 3 个人猜中 1 个，2 个人猜中 0 个
但不能保证那两个猜中 0 个的确实是 a[i] 和 b[i]
*/

typedef long long LL;

const int N = 300010;

int n, a[N], b[N], cnt[N];
pair<int, int> c[N];

void solve() {
    cin >> n;

    for (int i = 1; i <= n; i++) {
        cin >> a[i] >> b[i];
        cnt[a[i]]++;
        cnt[b[i]]++;
        c[i] = {min(a[i], b[i]), max(a[i], b[i])};
    }

    sort(c + 1, c + n + 1);

    vector<pair<int, int>> ans;

    for (int l = 1; l <= n; ) {
        int r = l;
        while (r <= n && c[r] == c[l]) r++;

        if (r - l == 1) {
            int x = c[l].first;
            int y = c[l].second;

            if (cnt[x] + cnt[y] == n - 1 &&
                a[x] != y && b[x] != y &&
                a[y] != x && b[y] != x) {
                ans.push_back({x, y});
            }
        }

        l = r;
    }

    cout << ans.size() << '\n';
    for (auto p : ans) {
        cout << p.first << ' ' << p.second << '\n';
    }

    for (int i = 0; i <= n; i++) {
        cnt[i] = 0;
    }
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
