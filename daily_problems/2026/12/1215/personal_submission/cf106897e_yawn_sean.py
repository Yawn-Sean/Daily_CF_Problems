# Submission link: https://codeforces.com/gym/106897/submission/402075680
def main(): 
    prs = []
    
    for i in range(2, 51):
        for j in range(2, i):
            if i % j == 0:
                break
        else:
            prs.append(i)
    
    msks = [0] * 2501
    cur = list(range(2501))
    
    k = len(prs)
    
    for i in range(k):
        p = prs[i]
        for j in range(p, 2501, p):
            msks[j] |= 1 << i
            while cur[j] % p == 0:
                cur[j] //= p
    
    subs = [1.0] * (1 << k)
    
    for i in range(1, 1 << k):
        v = i & -i
        bit = v.bit_length() - 1
        subs[i] = subs[i - v] * prs[bit]
    
    vis = [0] * 2501
    
    t = II()
    outs = []
    
    for _ in range(t):
        n = II()
        nums = LII()
        
        ans = -1
        
        for i in range(1 << k):
            flg = True
            res = subs[i]
            
            for x in nums:
                if msks[x] & i: continue
                if cur[x] == 1:
                    flg = False
                    break
                
                if not vis[cur[x]]:
                    res *= cur[x]
                    vis[cur[x]] = 1
            
            if flg and (ans == -1 or res < ans):
                ans = res
            
            for x in nums:
                vis[cur[x]] = 0
        
        outs.append(f'{ans}')
    
    print('\n'.join(outs))