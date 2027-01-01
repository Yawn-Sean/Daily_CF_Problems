struct Main {
    int n;
    vector<int> a;
    void main() {
        read();
        if (n == 3) {
            if (a[1] == a[2] && a[1] == a[3]) {
                cout << "1\n1 2 3\n";
            } else
                cout << "-1\n";
            return;
        }
        const int m = n / 4, r = n % 4;
        int tot = m * 4;
        if (r) tot += 4;
        cout << tot << "\n";
        for (int i = 4; i <= n; i += 4) fuck(i);
        if (r) fuck(n);
    }
    void read() {
        cin >> n;
        a.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) cin >> a[i];
    }
    void fuck(int i) const {
        cout << (i - 3) << " " << (i - 2) << " " << (i - 1) << "\n";
        cout << (i - 2) << " " << (i - 1) << " " << i << "\n";
        cout << (i - 3) << " " << (i - 2) << " " << i << "\n";
        cout << (i - 3) << " " << (i - 1) << " " << i << "\n";
    }
};

/*
a b c d
123 : b^c a^c a^b d
234 : b^c a^b^d a^c^d b^c
124 : a^c^d 0 a^c^d a^c^d
134 : 0 0 0 0
*/
