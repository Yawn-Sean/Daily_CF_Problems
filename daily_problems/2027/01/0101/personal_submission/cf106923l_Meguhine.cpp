struct Main {
    int n;
    // 因为懒得懒, 所以时间和位置都用 LL 表示吧
    vector<LL> a, ans; // a is sorted (guaranteed in statement)
    vector<vector<pair<LL, int>>> qry;
    void main() {
        read();
        work();
        for (auto x : ans) cout << x << "\n";
    }
    void read() {
        int Q;
        cin >> n >> Q;
        a.assign(n, 0);
        for (auto &x : a) cin >> x;
        qry.assign(n, {});
        ans.assign(Q, -1);
        for (int q = 0; q < Q; ++q) {
            int i, t;
            cin >> i >> t;
            qry[--i].emplace_back(t, q);
        }
    }
    vector<LL> s, p; // 倒序存储, 二分就手动二分吧
    LL off = 0; // s_real := s + off, p_real := p - off
    LL calc(const LL t) const {
        if (t >= s[0] + off) {
            const LL s_real = s[0] + off;
            const LL p_real = p[0] - off;
            return p_real + t - s_real;
        }
        int l = 1, r = int(s.size()) - 1, opt = -1;
        while (l <= r) {
            const int mid = (l + r) >> 1;
            if (t >= s[mid] + off) {
                opt = mid;
                r = mid - 1;
            } else
                l = mid + 1;
        }
        assert(opt != -1);
        const LL s_real = s[opt] + off;
        const LL p_real = p[opt] - off;
        return min(p_real + t - s_real, p[opt - 1] - off);
    }
    void work() {
        s.reserve(n), p.reserve(n);
        for (int i = n - 1; i >= 0; --i) {
            while (s.size()) {
                const LL s_real = s.back() + off;
                const LL p_real = p.back() - off;
                if (a[i] + s_real >= p_real - 1)
                    break;
                else
                    s.pop_back(), p.pop_back();
            }
            ++off;
            s.push_back(-off), p.push_back(a[i] + off);
            for (auto [t, q] : qry[i]) ans[q] = calc(t);
        }
    }
};

/*
感觉是很有意思的一道题呢
离线做, 从右往左遍历每个车
维护 s 数组和 p 数组, 表示从 s[i] 开始在 p[i] 往右走
对于询问, 我们二分即可, ans = min(t+p[i]-s[i], p[i+1])
现在考虑往前挪一个车时, s 和 p 怎样变化
发现只会有两种情况:
1. 开头的被 pop
2. 其余的留着, 但是 s+=1, p-=1
于是维护 offset, lazy update 一下就可以了
*/
