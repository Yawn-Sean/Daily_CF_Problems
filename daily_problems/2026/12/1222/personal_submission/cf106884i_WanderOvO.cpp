#include <bits/stdc++.h>

using namespace std;

/*
把排列分解成若干个置换环，每个环单独计算贡献

对于一个长度为 len 的环：
沿环把电荷写出来，首尾相接，把连续同号的段缩成一个点
如果整个环都是同号，缩点后没有交替，异号交换次数 r = 0
否则缩点后正负交替，正段数和负段数相等，都等于 r

环上至少要 len - 1 次交换
其中 r 次是异号交换，每次比同号交换多花 1 元
所以该环的最小费用是 len - 1 + r

实现时，直接数环上相邻电荷不同的边数 diff
因为 diff = 2 * r，所以 r = diff / 2
*/

typedef long long LL;

const int N = 2e5 + 10;

int n;
int p[N], c[N];
bool vis[N];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--) {
        cin >> n;
        for (int i = 1; i <= n; i++) cin >> p[i];
        for (int i = 1; i <= n; i++) cin >> c[i];

        for (int i = 1; i <= n; i++) vis[i] = false;

        LL ans = 0;

        for (int i = 1; i <= n; i++) {
            if (vis[i]) continue;

            int len = 0;
            int diff = 0;
            int first_c = 0;
            int last_c = 0;
            int cur = i;

            while (!vis[cur]) {
                vis[cur] = true;

                if (len == 0) {
                    first_c = c[cur];
                } else {
                    if (c[cur] != last_c) diff++;
                }

                last_c = c[cur];
                len++;
                cur = p[cur];
            }

            // 首尾相接的那条边
            if (last_c != first_c) diff++;

            ans += (len - 1) + diff / 2;
        }

        cout << ans << '\n';
    }

    return 0;
}
