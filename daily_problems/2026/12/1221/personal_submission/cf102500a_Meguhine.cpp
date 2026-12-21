struct Main {
    int n, m;
    vector<int> a, cnt_rk, cur_rk;
    vector<LL> ans, pre_rk, rec;
    vector<int> last_upd_rk;
    vector<int> vec;
    void main() {
        cin >> n >> m;
        a.assign(n + 1, 0);
        cnt_rk.assign(m + 1, 0);
        cnt_rk[0] = n;
        cur_rk.assign(m + 1, 1);
        ans.assign(n + 1, 0);
        pre_rk.assign(m + 1, 0);
        rec.assign(n + 1, 0);
        last_upd_rk.assign(m + 1, 0);
        for (int K, t = 0; t < m; ++t) {
            cin >> K;
            vec.assign(K, 0);
            for (auto &x : vec) cin >> x;
            sort(all(vec), [&](const int x, const int y) -> bool { return a[x] > a[y]; });
            for (int i = 0, j = 0; i < K; i = j) {
                for (; j < K && a[vec[i]] == a[vec[j]]; ++j);
                const int rk = a[vec[i]];
                pre_rk[rk] += 1ll * cur_rk[rk] * (t - last_upd_rk[rk]);
                pre_rk[rk + 1] += 1ll * cur_rk[rk + 1] * (t - last_upd_rk[rk + 1]);
                last_upd_rk[rk] = last_upd_rk[rk + 1] = t;
                for (int k = i; k < j; ++k) {
                    const int v = vec[k];
                    ++a[v];
                    ans[v] += pre_rk[rk] - rec[v];
                    rec[v] = pre_rk[rk + 1];
                }
                cnt_rk[rk] -= j - i;
                cnt_rk[rk + 1] += j - i;
                cur_rk[rk] += j - i;
            }
            // simple method but will TLE
            // for (int x = 0; x <= m; ++x) pre_rk[x] += cur_rk[x];
        }
        for (int x = 0; x <= m; ++x) {
            pre_rk[x] += 1ll * cur_rk[x] * (m - last_upd_rk[x]);
        }
        for (int i = 1; i <= n; ++i) {
            ans[i] += pre_rk[a[i]] - rec[i];
            cout << (long double)(ans[i]) / m << "\n";
        }
    }
};
