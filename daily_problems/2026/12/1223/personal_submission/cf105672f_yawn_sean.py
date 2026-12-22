# Submission link: https://codeforces.com/gym/105672/submission/403161696
def main(): 
    t = II()
    outs = []
    
    rnd = rd()
    
    for _ in range(t):
        n, k = MII()
        nums = LII()
        
        acc = [rnd] * (n + 1)
        for i in range(n):
            acc[i + 1] = acc[i] + nums[i] - k
        
        ans = n * (n + 1) // 2 - reversePairs(acc)
        
        pref = [0] * (n + 1)
        suff = [0] * (n + 1)
        
        cnt = Counter()
        
        cur = 0
        for i in range(n + 1):
            cur = cur + cnt[acc[i] + 1]
            cnt[acc[i]] += 1
            pref[i] = cur
        
        cnt = Counter()
        
        cur = 0
        for i in range(n, -1, -1):
            cur = cur + cnt[acc[i] - 1]
            cnt[acc[i]] += 1
            suff[i] = cur
        
        ans += pref[n] - min(pref[i] + suff[i + 1] for i in range(n))
        
        outs.append(f'{ans}')
    
    print('\n'.join(outs))