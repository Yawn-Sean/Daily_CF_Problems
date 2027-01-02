int ask(int x, int y) {
    printf("1 %d %d\n", x, y);
    fflush(stdout);
    scanf("%d", &x);
    return x;
}
int ask(int x, int y, int z) {
    printf("2 %d %d %d\n", x, y, z);
    fflush(stdout);
    scanf("%d", &x);
    return x;
}
void solve() {
    int n, l = 1, r = 2;
    scanf("%d", &n);

    for (int i = 3; i <= n; ++i) {
        if (ask(l, r, i))
            r = i;
        else if (ask(r, l, i))
            l = i;
    }
    if (!ask(l, r)) swap(l, r);

    vector<int> p(n);
    p[0] = l, p[n - 1] = r;
    for (int i = 1, x = 1; x <= n; ++x) {
        if (x == l || x == r) continue;
        p[i++] = x;
    }
    auto cmp = [&](int x, int y) -> bool { return ask(l, x, y) == 1; };
    stable_sort(p.begin() + 1, p.end() - 1, cmp);

    printf("!");
    for (auto x : p) printf(" %d", x);
    printf("\n");
    fflush(stdout);
}

/*
只要 ~ 10 * n 次操作就可以了
另外 std::sort 会使用超限的比较次数, 会 WA 10, 得换 std::stable_sort
*/
