import sys
from math import gcd

input = lambda: sys.stdin.readline().rstrip()


def solve() -> str:
    n = int(input())
    a = sorted(map(int, input().split()))
    if n == 1:
        return "1"
    g = 0
    for i in range(1, n):
        x = a[i] - a[i - 1]
        g = gcd(g, x // (x & (-x)))
    return str((a[-1] - a[0]) // g + 1)


print('\n'.join(solve() for _ in range(int(input()))))
