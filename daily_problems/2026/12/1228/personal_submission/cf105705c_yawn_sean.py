# Submission link: https://codeforces.com/gym/105705/submission/403779818
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n = II()
        x1, x2 = MII()
        intervals = [tuple(MII()) for _ in range(n)]
        intervals.sort()
        
        pref_mx = [-1] * (n + 1)
        for i in range(n):
            pref_mx[i + 1] = fmax(pref_mx[i], intervals[i][1])
        
        suff_mn = [inf] * (n + 1)
        
        for i in range(n - 1, -1, -1):
            suff_mn[i] = fmin(suff_mn[i + 1], intervals[i][1])
        
        ans = 0
        
        for i in range(n):
            wl = fmax(x1, intervals[i][0])
            wr = fmin(x2, fmin(pref_mx[i + 1], suff_mn[i + 1]))
            ans = fmax(ans, wr - wl)
        
        outs.append(f'{ans}')
    
    print('\n'.join(outs))