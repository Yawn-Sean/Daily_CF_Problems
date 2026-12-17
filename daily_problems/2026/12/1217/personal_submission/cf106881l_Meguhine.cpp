// https://github.com/EricMegalovania/jyc-cp-template/blob/master/Template/Strings/Suffix%20Array.h
// https://github.com/EricMegalovania/jyc-cp-template/blob/master/Template/Strings/Suffix%20Array%20LCP.h
struct Main {
    int n, m;
    vector<int> a, b;
    LCP<vector<int>> sa;
    void main() {
        read();
        init_sa();
        int Q;
        cin >> Q;
        while (Q--) {
            LL x;
            cin >> x;
            --x;
            int i = x % n;
            int j = x % m;
            int res = a[i] + b[j];
            const auto [p, q] = id2node[find_next((i + 1) % n, (j + 1) % m)];
            if (a[p] + b[q] >= 10) ++res;
            if (res >= 10) res -= 10;
            cout << res << "\n";
        }
    }
    void read() {
        cin >> n >> m;
        a.assign(n, 0);
        b.assign(m, 0);
        for (auto &x : a) cin >> x;
        for (auto &x : b) cin >> x;
    }
    void init_sa() {
        vector<int> c{0};
        c.reserve(n + m + 2);
        for (auto x : a) c.push_back(x + 1);
        c.push_back(11);
        for (auto x : b) c.push_back(10 - x);
        sa.init(c, 11);
        sa.init_st();
    }
    int lcp(int i, int j) const { // i, j are 0-index-based
        assert(0 <= i && i < n);
        assert(0 <= j && j < m);
        return sa.lcp(i + 1, j + n + 2);
    }
    struct Hash_ai2 {
        LL operator()(const ai2 &x) const { return LL(x[0]) << 20 | x[1]; };
    };
    unordered_map<ai2, int, Hash_ai2> node2id;
    vector<ai2> id2node;
    vector<int> to; // -1 means undetermined
    int get_id(const ai2 &x) {
        auto it = node2id.find(x);
        if (it != node2id.end()) return it->second;
        int res = int(node2id.size());
        to.push_back(-1);
        id2node.push_back(x);
        return node2id[x] = res;
    }
    // find_next: 从 {i, j} 开始, 到哪个二元组, 其和 != 9, 返回二元组对应的 id
    int find_next(const int i, const int j) {
        const ai2 key{i, j};
        const int u = get_id(key);
        if (to[u] != -1) return to[u];
        int l = lcp(i, j);
        if (l == 0) return to[u] = u;
        int ni = i + l - 1;
        int nj = j + l - 1;
        if (a[ni] + b[nj] != 9) return to[u] = get_id({ni, nj});
        if (++ni == n) ni = 0;
        if (++nj == m) nj = 0;
        return to[u] = find_next(ni, nj);
    };
};
