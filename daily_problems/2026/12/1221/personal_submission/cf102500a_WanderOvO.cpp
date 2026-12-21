#include <bits/stdc++.h>

using namespace std;

/*
最开始有 n 个数都是 0
w 次操作，每次操作会选择 n 个位置中的几个，去加上 1
每次加完之后需要算每个位置的数的排名，最终求每个位置的平均排名

暴力做法就是每次操作暴力加，然后再暴力看排名
这两个步骤都要优化
等等，注意到一个事情
限制了 sum(k) <= 1e6，所以暴力加是可以的，关键在于如何快速计算排名的变化

想到一个事情，对于每次操作，可否先排个序
每次操作给了一堆下标
我按照这些下标位置的数目前的大小排个序，从大到小去操作

我如果只对一个位置 i 的数 + 1，影响是什么
首先，i 位置的数的排名变了
另外，还影响和位置 i 的数之前并列的数的排名
并且只会让这些人的排名加 1
对于原先 > 位置 i 的数的排名，最多平局，不影响它们原来的排名
对于原先 < 位置 i 的数的排名，是不受影响的

我们看起来不能只看某个位置的排名变化并计算
看起来只能走同时维护每个位置的排名的路子
这个题只需要求所有操作都完成之后的平均排名，不需要每次修改完回答排名

求平均排名和求每轮排名的和是一样的

感觉还是要有类似于“懒操作”的东西
我们尝试只改动被操作的位置的排名
没被操作过的位置的排名，我们打标记标志他们的排名下降了
等到那些没被操作的位置被操作时，我们再把这个下降排名施加到这个元素上
我们这里把分数相同的数看成一组去打懒标记
但是这还涉及一个持续时间的问题，我们可能要知道每个元素在每个分数呆了多久
不然我们只能维护当前排名，维护不了累积排名和

为了维护累积名次和，我们需要给每个分数 score 去维护一个前缀和
这个前缀和的意思是
从第 1 个问题到第 i 个问题，score 这个分数的排名累加起来是多少
具体来说就是第 1 个问题答完后 score 排多少名 + ... + 第 i 个问题答完后 score 排多少名
对于每个位置来说，我们需要维护它刚到达某个 score 时，这个 score 的排名累加和是多少
以及它离开这个 score，变成 score + 1 时排名累加和是多少
注意边界，我们应该记录这个位置到达这个 score 前的排名累加和
不要等 score 这一轮的排名加进去再记录
离开这个 score 变成 score + 1 时，记录的也是 score 这一轮的排名加进去之前的排名和
离开的 - 进入的就是这个人在这个分数上的累加排名和
其实只要记录进入时的就行，离开时的顺手查一下即可
别忘了 score + 1 的进入时的和也要这个时候记录

当 w 周过去之后，我们可以假装有一个全部位置 + 1 的操作
这样在最后那段不动的也加进去了

考虑一下如何实现
rk[i] 表示数值 i 目前的排名
val[i] 表示位置 i 目前的数值是多少
sum[i] 表示数值 i 从最开始到现在，排名累加和是多少
ans[i] 表示 i 位置目前的排名累加和
base_sum[i] 表示 i 位置到达目前这个分数的时刻 - 1 时，这个分数的排名累加和是多少

假设目前是第 i 轮操作，操作 pos 位置的数 + 1
int old_val = val[pos]
val[pos]++
rk[old_val]++
ans[pos] += sum[old_val] - base_sum[pos]
base_sum[pos] = sum[val[pos]]

等第 i 轮每个位置操作结束后
对于每个值 v，sum[v] += rk[v]
这个是没有懒标记的版本

加上懒标记的话，就是不能每轮暴力更新所有的 sum
我们修改定义，每个 sum[i] 表示从 1 时刻到 update_time[i] 时刻的排名累加和
假设当前时刻是 t，需要保证 update_time[i] 到 t 时刻的 rk[i] 不变
那么当前时刻 v 值的累积排名和其实就是 sum[v] + (t - update_time[v]) * rk[v]

AI 提示：
当一个量不断发生增量修改，并且要求这个量在历史上的累计值时
也可以尝试将历史值的累加转化为每次增量的累计贡献
*/

typedef long long LL;

const int N = 3e5 + 10;

LL n, w;
LL rk[N], val[N], sum[N], base_sum[N], ans[N];
LL update_time[N];

LL get_sum(LL val, LL cur_time) {
    return sum[val] + (cur_time - update_time[val]) * rk[val];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    cin >> n >> w;
    for (int i = 0; i < N; i++) {
        rk[i] = 1;
    }
    
    for (int i = 1; i <= w; i++) {
        int cnt;
        cin >> cnt;
        for (int j = 1; j <= cnt; j++) {
            int pos;
            cin >> pos;
            int old_val = val[pos];
            int new_val = old_val + 1;
            LL old_rk = rk[old_val];
            val[pos]++;
            rk[old_val]++;
            
            sum[old_val] += (i - 1 - update_time[old_val]) * old_rk;
            update_time[old_val] = i - 1;
            
            ans[pos] += sum[old_val] - base_sum[pos];
            base_sum[pos] = get_sum(new_val, i - 1);
        }
    }
    
    for (int pos = 1; pos <= n; pos++) {
        int old_val = val[pos];
        ans[pos] += get_sum(old_val, w) - base_sum[pos];
    }
    
    for (int i = 1; i <= n; i++) {
        double res = (1.0 * ans[i]) / w;
        cout << setprecision(9) << fixed << res << "\n";
    }

    
    return 0;
}
