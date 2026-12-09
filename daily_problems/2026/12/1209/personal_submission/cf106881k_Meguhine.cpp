struct Main {
    int n;
    vector<int> fen, pos, ans;
    void main() {
        cin >> n;
        fen.assign(n + 1, n + 1);
        pos.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            int x;
            cin >> x;
            pos[x] = i;
        }
        ans.assign(n + 1, 0);
        for (int x = n; x > 0; --x) {
            ans[pos[x]] = query(pos[x] - 1) - 1;
            update(pos[x], x);
        }
        for (int i = 1; i <= n; ++i) cout << ans[i] << " \n"[i == n];
    }
    static constexpr int lowbit(int x) { return x & (-x); }
    int query(int p) const {
        int res = n + 1;
        for (; p > 0; p -= lowbit(p)) updmn(res, fen[p]);
        return res;
    }
    void update(int p, int x) {
        for (; p <= n; p += lowbit(p)) updmn(fen[p], x);
    }
};
