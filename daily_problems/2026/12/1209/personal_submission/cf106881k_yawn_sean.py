# Submission link: https://codeforces.com/gym/106881/submission/401271516
def main(): 
    n = II()
    p = LII()
    
    seg = SegTree(fmin, n + 1, n + 1)
    
    ans = [0] * n
    
    for i in range(n):
        ans[i] = seg.prod(p[i], n + 1) - 1
        seg.set(p[i], p[i])
    
    print(' '.join(map(str, ans)))