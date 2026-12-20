# Submission link: https://codeforces.com/gym/102500/submission/402642349
def main(): 
    n, w = MII()
    
    cnt = [0] * n
    
    ans = [0] * n
    cur = [0] * n
    
    ks = [1] * (w + 1)
    bs = [0] * (w + 1)
    
    for i in range(w):
        m, *vals = LII()
        
        for v in vals:
            v -= 1
    
            total = ks[cnt[v]] * i + bs[cnt[v]]
            ks[cnt[v]] += 1
            bs[cnt[v]] = total - ks[cnt[v]] * i
            
            ans[v] += ks[cnt[v]] * i + bs[cnt[v]] - cur[v]
            
            cnt[v] += 1
            cur[v] = ks[cnt[v]] * i + bs[cnt[v]]
    
    for i in range(n):
        ans[i] += ks[cnt[i]] * w + bs[cnt[i]] - cur[i]
    
    print('\n'.join(f'{x / w:.10f}' for x in ans))