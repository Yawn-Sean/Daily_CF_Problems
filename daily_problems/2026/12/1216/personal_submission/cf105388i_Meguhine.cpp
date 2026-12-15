// 这是怎么有 2300 的
struct Main {
    int n;
    void main() {
        cin >> n;
        for (int i = 0; i < n; ++i) {
            cout << "4\n"
                 << "1 0\n"
                 << "-2 -1\n"
                 << "1 1\n"
                 << "2 " << (-1 - i) << "\n";
        }
    }
};
