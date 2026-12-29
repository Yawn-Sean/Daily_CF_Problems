/*
重新理一下思路，整体上是化归的思想
先考虑边界和无解
n < x，且 n 的二进制最高位没有 x 高时，凑不出来
x = 0 时，不用操作
x = 1 时，选 1 能凑出来
x = 2 时，最好的方案是选 1 和 2
x = 3 时，最好的方案是选 2

然后考虑其他情况
首先需要回忆起连续的自然数异或和的结论
然后我们发现，x <= n 且 x % 4 = 0 或者 3 时，1 次操作就能构造出来
假设我们目前操作得到的答案是 ans，那么选一个前缀 i 操作的话，相当于把 1 到 i 异或的和给异或到 ans 上

我们破坏一个条件，如果 x > n 且 x % 4 = 0 或者 3 时，怎样构造？
注意到 x = n + 1 且 n % 4 = 2 时，即使 x > n 也能一次解决
对于无法一次解决的情况，怎么搞？
由于 n 的二进制最高位已经 >= x 的二进制最高位了
所以可以先把 x 的二进制最高位给搞掉，直接选 2^k 就行
剩下的部分记为 y，则 y <= n，且 y % 4 = 0 或者 3，所以再来 1 次就搞定了

我们再考虑 x % 4 = 1 或者 2 的情况怎么搞
可以注意到，通过异或 1，可以使得问题转化成余数为 0 或者 3 的情况
如果新的 x > n，就转化成 x <= n 的情况
最后 x <= n 的情况直接解决
这个 1 是必须异或的吗？其实是的
因为我们注意到选前缀 i 时，得到的异或和的后两位只可能是 00，01 和 11
所以如果我们最终要凑的数 % 4 = 1 或者 2，就必须得选 01 的
后边我们选的数都不是 01 
所以最开始的先异或 1 是必须的
*/

#include <bits/stdc++.h>

using namespace std;

typedef long long LL;

void calc(LL n, LL x) {
    vector<LL> res;
    if (n < x) {
        if (n + 1 == x && n % 4 == 2) {
            cout << "1\n" << n << "\n";
            return;
        }
        
        if (n + 1 == x && n % 4 == 0) {
            cout << "2\n1 " << n << "\n";
            return;
        }
        
        int h = 0;
        for (int i = 0; i < 63; i++) {
            if ((x >> i) & 1) {
                h = i;
            }
        }
        
        x ^= (1LL << h);
        res.push_back(1LL << h);
    }
    
    if (x == 0) {

    } else if (x == 1) {
        res.push_back(1);
    } else if (x == 2) {
        res.push_back(1);
        res.push_back(2);
    } else if (x == 3) {
        res.push_back(2);
    } else {
        if (x % 4 == 0) {
            res.push_back(x);
        } else if (x % 4 == 1) {
            x ^= 1;
            res.push_back(1);
            res.push_back(x);
        } else if (x % 4 == 2) {
            x ^= 1;
            res.push_back(1);
            res.push_back(x - 1);
        } else {
            res.push_back(x - 1);
        }
    }
    
    cout << res.size() << "\n";
    if (res.size() > 0) {
        for (auto pos : res) {
            cout << pos << " ";
        }
        cout << "\n";
    }
}

void solve() {
    LL n, x;
    cin >> n >> x;
    if (n < x) {
        int h1 = 0, h2 = 0;
        for (int i = 0; i < 63; i++) {
            if ((n >> i) & 1) {
                h1 = i;
            }
            if ((x >> i) & 1) {
                h2 = i;
            }
        }
        
        if (h1 < h2) {
            cout << "-1\n";
            return;
        } else {
            calc(n, x);
        }
    } else {
        calc(n, x);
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
