struct Main {
    int a, b, ans = 0;
    void main() {
        cin >> a >> b;
        if (a == 1 && b == 1)
            ans = 2;
        else if (a == 1 && b == 2)
            ans = 3;
        else if (a == 2 && b == 1)
            ans = 3;
        else {
            ans = 2; // 0^a+1^b, 1^b+0^a
            if (a == 2) ++ans; // 011...110
            if (b == 2) ++ans; // 100...001
            if (a == b)
                ans += 2; // 0101... and 1010...
            else if (a + 1 == b || b + 1 == a)
                ++ans;
        }
        cout << (1ll * a * (a + 1) / 2 + 1ll * b * (b + 1) / 2)
             << " " << ans << "\n";
    }
};
