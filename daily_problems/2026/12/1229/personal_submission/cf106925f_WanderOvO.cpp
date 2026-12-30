#include <bits/stdc++.h>

using namespace std;

typedef long long LL;

/*
对于一个连通块，确定了根的值，其他点的值就都确定了

反过来考虑，假如 i 不改，那根的值就只能是 t[i] + dis[i]
所以看一下要求根取哪个值的点最多，这些点就都可以不改

假如把 x 挂到 y 下面，且 y 的值比 x 大 w
则原来要求 x 取 val 的那些点，现在就要求 y 取 val + w
用 map 统计每个值出现了多少次，启发式合并即可
*/

const int N = 200010;

int p[N], sz[N], mx[N];
LL dis[N];
map<LL, int> cnt[N];

// dis[x] 表示父亲的值减去自己的值
int find(int x) {
    if (p[x] != x) {
        int fa = p[x];
        p[x] = find(fa);
        dis[x] += dis[fa];
    }
    return p[x];
}

void solve() {
    int n, m; 
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        LL t;
        cin >> t;
        p[i] = i;
        sz[i] = mx[i] = 1;
        dis[i] = 0;
        cnt[i].clear();
        cnt[i][t] = 1;
    }

    int ans = 0;
    while (m--) {
        int u, v;
        LL d;
        cin >> u >> v >> d;
        int x = find(u), y = find(v);
        if (x == y) {
            if (dis[u] - dis[v] != d) {
                cout << "-1\n";
            } else {
                cout << ans << "\n";
            }
            continue;
        }

        LL w = d + dis[v] - dis[u];
        if (sz[x] > sz[y]) {
            swap(x, y);
            w = -w;
        }
        p[x] = y;
        dis[x] = w;
        sz[y] += sz[x];

        ans += mx[x] + mx[y];
        for (auto it : cnt[x]) {
            int val = it.first, c = it.second;
            cnt[y][val + w] += c;
            int s = cnt[y][val + w];
            mx[y] = max(mx[y], s);
        }
        cnt[x].clear();
        ans -= mx[y];
        cout << ans << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T = 1;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
