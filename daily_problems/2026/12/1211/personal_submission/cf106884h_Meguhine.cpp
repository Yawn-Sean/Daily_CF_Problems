struct Main {
    LL l, r, ans;
    void main() {
        cin >> l >> r;
        if (l == r)
            ans = calc(l, 1);
        else if (l + 1 == r) {
            ans = min({calc(l, 1), calc(r, 1), calc(l * r, 2)});
        } else {
            ans = 3;
            { // check ans == 1
                LL x = isqrt(l);
                if (x * x == l)
                    ans = 1;
                else {
                    ++x;
                    if (x * x <= r) ans = 1;
                }
            }
            if (ans != 1) { // check ans == 2
                if (r >= l * 4)
                    ans = 2;
                else {
                    LL x = LL(sqrt(r + 1));
                    if (x * x == r + 1) ans = 2;
                }
            }
        }
        cout << ans << "\n";
    }
    static LL isqrt(LL x) {
        LL y = LL(sqrt(x));
        while ((y + 1) * (y + 1) <= x) ++y;
        return y;
    }
    static LL calc(LL x, int b) {
        LL y = isqrt(x);
        if (y * y == x) return b;
        ++y;
        return y * y - x + b;
    }
};
