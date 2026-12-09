struct Main {
    // lbmask(x): [0,x] bits are 1, others are 0
    static constexpr LL lbmask(const int x) { return (1ll << (x + 1)) - 1; }
    unordered_map<LL, int> mp;
    int query(const LL x) {
        assert(x <= lbmask(31));
        auto it = mp.find(x);
        if (it != mp.end()) return it->second;
        printf("query %lld\n", x);
        fflush(stdout);
        int res;
        scanf("%d", &res);
        return mp[x] = res;
    }
    int n;
    vector<int> ans;
    void main() {
        scanf("%d", &n);
        int mn = query(0), mx = query(lbmask(31));
        work(0, 31, mn, mx);
        printf("answer");
        for (auto x : ans) printf(" %d", x);
        printf("\n");
        fflush(stdout);
    }
    void work(const LL p, const int R, const int mn, const int mx) {
        if (mn == mx) return void(ans.push_back(mn));
        int l = 0, r = R - 1, b = R;
        while (l <= r) {
            const int mid = (l + r) >> 1;
            if (query(p | lbmask(mid)) == mx) {
                b = mid;
                r = mid - 1;
            } else
                l = mid + 1;
        }
        assert(b != -1);
        if (b == 0) {
            ans.push_back(mn);
            ans.push_back(mx);
            return;
        }
        work(p, b - 1, mn, query(p | lbmask(b - 1)));
        const LL q = p | (1ll << b);
        work(q, b - 1, query(q), mx);
    }
};

/*
首先发现, 不能确定每个数的每一位, 这样消耗的次数太多了, 况且我们只要知道相对顺序就可以了
通过 query 0 我们能找到最小的数 mn
假设当前问题内, query q 能找到 mn
再假设当前问题内, mn 和 mx 的 [b+1,] 位是相同的, 第 b 位不同 (0-index-based)
显然只有第 b 位会真正的产生影响
因此我们二分 b, 让 q 的 [b+1,] 保持不变, [0,b]
然后我们通过 q 的 [b+1,] 这个前缀, 就把问题分割成了两个子问题, 可以递归处理了
不过我的代码太丑了, 相同的值可能会重复查, 所以存个 umap
*/
