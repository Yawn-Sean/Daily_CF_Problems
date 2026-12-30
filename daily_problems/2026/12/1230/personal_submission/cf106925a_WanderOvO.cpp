#include <bits/stdc++.h>

using namespace std;

typedef long long LL;

/*
对于每条边 u, v，需要 p[u] ^ p[v] 的 popcount 为奇数
假设 p[u] 和 p[v] 分别有 cnt[u] 和 cnt[v] 个 1
注意到异或操作的话，得到的新的数的 popcount = cnt[u] + cnt[v] - 2 * (都是 1 的位置数)
所以 popcount 为奇数，要求 cnt[u] + cnt[v] 为奇数
所以 cnt[u] 和 cnt[v] 奇偶性不同
把 0 到 n - 1 所有数按照 popcount 的奇偶分成两类
对于树来说，要么是奇数层选 popcount 为奇数的，偶数层选 popcount 为偶数的
要么是反过来
二者都不行那就是不行了
*/

const int N = 200010;

vector<int> g[N];
int dep[N], res[N];

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) {
        g[i].clear();
        dep[i] = -1;
    }
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    vector<int> node[2];
    queue<int> q;
    dep[1] = 0;
    q.push(1);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        node[dep[u]].push_back(u);
        for (int v : g[u]) {
            if (dep[v] == -1) {
                dep[v] = dep[u] ^ 1;
                q.push(v);
            }
        }
    }

    vector<int> num[2];
    for (int i = 0; i < n; i++) {
        num[__builtin_popcount(i) & 1].push_back(i);
    }

    int f = -1;
    if ((int)node[0].size() == (int)num[0].size() &&
        (int)node[1].size() == (int)num[1].size()) {
        f = 0;
    } else if ((int)node[0].size() == (int)num[1].size() &&
               (int)node[1].size() == (int)num[0].size()) {
        f = 1;
    }

    if (f == -1) {
        cout << "-1\n";
        return;
    }

    for (int d = 0; d < 2; d++) {
        for (int i = 0; i < (int)node[d].size(); i++) {
            res[node[d][i]] = num[d ^ f][i];
        }
    }

    for (int i = 1; i <= n; i++) {
        cout << res[i] << " ";
    }
    cout << "\n";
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
