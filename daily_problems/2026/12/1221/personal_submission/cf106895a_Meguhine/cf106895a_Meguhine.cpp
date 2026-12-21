struct Main {
    string s;
    void main() {
        cin >> s;
        auto a = s | views::transform([](char c) { return int(c) - '0'; });
        if (int(s.back() - '0') % 2 == 0 && accumulate(all(a), 0) % 3 == 0)
            cout << "YES\n";
        else
            cout << "NO\n";
    }
};
