struct Main {
    int n;
    string s;
    deque<char> a;
    deque<int> pos;
    vector<int> ans;
    void main() {
        cin >> n >> s;
        ans.assign(n, 0);
        a = {s[0]};
        pos = {0};
        for (int j = 0, i = 1; i < n; ++i) {
            if (j > 0 && a[j - 1] == s[i])
                ans[i] = pos[--j];
            else if (j + 1 < int(a.size()) && a[j + 1] == s[i])
                ans[i] = pos[++j];
            else {
                if (j == 0) {
                    int x = pos[0];
                    pos.push_front(ans[i] = --x);
                    a.push_front(s[i]);
                } else {
                    int x = pos.back();
                    pos.push_back(ans[i] = ++x);
                    a.push_back(s[i]);
                    ++j;
                }
            }
        }
        cout << a.size() << "\n";
        for (auto c : a) cout << c;
        cout << "\n";
        for (auto x : ans) cout << (x - pos[0] + 1) << " ";
        cout << "\n";
    }
};
