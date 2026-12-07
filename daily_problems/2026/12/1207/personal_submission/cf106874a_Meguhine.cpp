struct Main {
    int n, Q;
    string s;
    vector<int> tor;
    vector<int> col;
    int tot = 0;
    void main() {
        cin >> n >> Q >> s;
        tor.assign(n, 0);
        tor[n - 1] = n - 1;
        for (int i = n - 2; i >= 0; --i)
            tor[i] = s[i] == s[i + 1] ? tor[i + 1] : i;
        col.assign(n + 1, -1);
        for (int i = 0; i < n; ++i) {
            const int j = i + s[i] - '0' - 1;
            if (tor[i] >= j) {
                if (col[i] == -1) col[i] = ++tot;
                col[j + 1] = col[i];
            }
        }
        for (int l, r; Q--;) {
            cin >> l >> r;
            --l;
            cout << ((col[l] != -1 && col[l] == col[r]) ? "YES" : "NO") << "\n";
        }
    }
};
