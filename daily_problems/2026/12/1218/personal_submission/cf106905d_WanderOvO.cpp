#include <bits/stdc++.h>

using namespace std;

/*
先判断无解，如果本来就走不到当然无解
为啥要走到某个点按按钮？可能是因为走过去代价小，且能让后边真实走的时候更好走
我们能预处理到每个点的最短路，并且知道每个点按按钮后，缩减比例是多少
我们实际走的时候，是先进行了若干次折扣，最后从 1 再一口气走到 n 的
那么我们当然会关心，为了到达某个折扣，最少得用多少代价

有一个小小的猜测，我为了拿折扣，会不会每次都是往同一个 v 走呢？
也就是说，假如第一次拿折扣是在 v 拿的，会不会后边还是去 v 拿最优？
考虑 u 和 v，折扣分别是 a[u] 和 a[v]，初始最短路分别是 d[u] 和 d[v]
选两次 u，就是 d[u] *(1 + a[u] / 1e6)
选两次 v，就是 d[v] *(1 + a[v] / 1e6)
选 u 再选 v，就是 d[u] + a[u] * d[v] / 1e6
选 v 再选 u，就是 d[v] + a[v] * d[u] / 1e6
这里都没算后边的
假如有一个图
1 -> 2，长度 1，2 的折扣力度很小
1 -> 3，长度 1e6，3 的折扣力度很大
可以先多走 1 -> 2 攒折扣力度
然后再走 1 -> 3，就比 1e6 小很多了，并且折扣力度也大了很多
所以并不是一直只走同一个 v 得到折扣

我们好像最好只考虑未来的代价，然后往前推，这样比较好把折扣算进去，更方便一些
我们考虑 dp[i] 表示目前在 1 号点，还能至多用 i 次折扣，问到达 n 要多少代价
如果我们知道 dp[i - 1]，那么 dp[i] = min(d[v] + dp[i - 1] * a[v] / 1e6)
dp[i] = min(dp[i], d[n])
这个 DP 直接算是 O(kn) 的
注意到 dp[i - 1] 是定值
min(d[v] + a[v] / 1e6 * dp[i - 1]) 
相当于 d[v] + a[v] / 1e6 * x 的直线取 min
把这个 min 的分段函数求出来，每次 DP 转移只需要二分看到底落到哪段上即可

不会凸包，让 AI 给写一个吧
*/


typedef long long LL;

const int N = 200010;
const LL INF = (1LL << 62);

int n, m, k;
int a[N];
LL dist[N];
vector<pair<int, int>> e[N];

struct Line {
    int num;  
    LL b;      
};

Line lines[N], hull[N];
long double cut[N];

bool cmp_line(const Line &x, const Line &y) {
    if (x.num != y.num) return x.num > y.num;
    return x.b < y.b;
}

long double intersect(const Line &A, const Line &B) {
    return ((long double)B.b - (long double)A.b) * 1000000.0L
            / ((long double)A.num - (long double)B.num);
}

void dijkstra() {
    for (int i = 1; i <= n; i++) {
        dist[i] = INF;
    }

    priority_queue<pair<LL, int>,
                   vector<pair<LL, int>>,
                   greater<pair<LL, int>>> pq;

    dist[1] = 0;
    pq.push({0, 1});

    while (!pq.empty()) {
        auto cur = pq.top();
        pq.pop();

        LL du = cur.first;
        int u = cur.second;

        if (du != dist[u]) continue;

        for (auto edge : e[u]) {
            int v = edge.first;
            int w = edge.second;

            if (dist[v] > du + w) {
                dist[v] = du + w;
                pq.push({dist[v], v});
            }
        }
    }
}

void solve() {
    cin >> n >> m >> k;

    for (int i = 1; i <= n; i++) {
        e[i].clear();
        cin >> a[i];
    }

    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        e[u].push_back({v, w});
    }

    dijkstra();

    if (dist[n] >= INF / 2) {
        cout << -1 << '\n';
        return;
    }

    int cnt = 0;

    for (int v = 1; v <= n; v++) {
        if (dist[v] < INF / 2) {
            lines[cnt++] = {a[v], dist[v]};
        }
    }

    lines[cnt++] = {0, dist[n]};

    sort(lines, lines + cnt, cmp_line);

    int tot = 0;
    for (int i = 0; i < cnt; i++) {
        if (tot == 0 || lines[i].num != lines[tot - 1].num) {
            lines[tot++] = lines[i];
        }
    }
    cnt = tot;

    int sz = 0;
    for (int i = 0; i < cnt; i++) {
        Line cur = lines[i];

        while (sz >= 2) {
            long double x = intersect(hull[sz - 1], cur);
            if (x <= cut[sz - 2]) {
                sz--;
            } else {
                break;
            }
        }

        if (sz == 0) {
            hull[sz++] = cur;
        } else {
            cut[sz - 1] = intersect(hull[sz - 1], cur);
            hull[sz++] = cur;
        }
    }

    long double dp = (long double)dist[n];

    for (int i = 0; i < k; i++) {
        int id = upper_bound(cut, cut + sz - 1, dp) - cut;
        dp = (long double)hull[id].num / 1000000.0L * dp
             + (long double)hull[id].b;
    }

    cout << fixed << setprecision(15) << dp << '\n';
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
