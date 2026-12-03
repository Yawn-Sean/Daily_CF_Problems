#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
using u64 = unsigned long long;
using i128 = __int128_t;
namespace rgs = ranges;

void print(vector<int>& a) {
    for (const auto& v : a) {
        cout << v << " ";
    }
    cout << "\n";
    cout.flush();
}

vector<int> input() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto& x : a) {
        cin >> x;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    int cnt = 1, cnt2 = 1;
    for (int i = 0; i < n; i++) {
        a[i] = cnt, b[i] = cnt2;
        if (i & 1) {
            if (i > 0) {
                cnt = (cnt - 1 ^ 1) + 1;
            }
        } else {
            cnt2 = (cnt2 - 1 ^ 1) + 1;
        }
    }

    cout << 2 << "\n";
    if (n % 4 == 2) {
        print(b);
    } else {
        print(a);
    }

    vector<int> ans;
    auto check = [&](vector<int>& in, vector<int>& c, int st) -> int {
        if (st < 0 || st >= n) {
            return 0;
        }
        ans.clear();
        int now = st;
        if (c[now] != in[0]) {
            return 0;
        }
        ans.push_back(now + 1);
        for (int i = 1; i < in.size(); i++) {
            if (now - 1 >= 0 && c[now - 1] == in[i]) {
                now--;
            } else if (now + 1 < n && c[now + 1] == in[i]) {
                now++;
            } else {
                return 0;
            }
            ans.push_back(now + 1);
        }
        return 1;
    };

    int q;
    cin >> q;
    while (q--) {
        auto in = input();
        int m = in.size();

        if (n % 4 == 2) {
            int st = (in.front() == 2 ? 1 : 3), st2 = st, now = st;
            for (int i = 1; i < m; i++) {
                if (in[i] == in[i - 1]) {
                    if (now & 1) {
                        now++;
                    } else {
                        now--;
                    }
                } else {
                    if (now & 1) {
                        now--;
                    } else {
                        now++;
                    }
                }
                st2 = min(st2, now);
            }
            st -= st2;
            if (check(in, b, st)) {
                print(ans);
                continue;
            }

            st = (in.front() == 2 ? 1 : 0), st2 = st, now = st;
            for (int i = 1; i < m; i++) {
                if (in[i] == in[i - 1]) {
                    if (now & 1) {
                        now++;
                    } else {
                        now--;
                    }
                } else {
                    if (now & 1) {
                        now--;
                    } else {
                        now++;
                    }
                }
                st2 = min(st2, now);
            }
            st -= st2;
            if (check(in, b, st)) {
                print(ans);
                continue;
            }
        } else {
            int st = (in.front() == 2 ? 2 : 0), st2 = st, now = st;
            for (int i = 1; i < m; i++) {
                if (in[i] == in[i - 1]) {
                    if (now & 1) {
                        now--;
                    } else {
                        now++;
                    }
                } else {
                    if (now & 1) {
                        now++;
                    } else {
                        now--;
                    }
                }
                st2 = min(st2, now);
            }
            st = st - st2;

            if (check(in, a, st)) {
                print(ans);
                continue;
            }
            st = (in.front() == 2 ? 3 : 1), st2 = st, now = st;
            for (int i = 1; i < m; i++) {
                if (in[i] == in[i - 1]) {
                    if (now & 1) {
                        now--;
                    } else {
                        now++;
                    }
                } else {
                    if (now & 1) {
                        now++;
                    } else {
                        now--;
                    }
                }
                st2 = min(st2, now);
            }
            st = st - st2;

            if (check(in, a, st)) {
                print(ans);
                continue;
            }
        }
        cout << "NO\n";
    }
    return 0;
}