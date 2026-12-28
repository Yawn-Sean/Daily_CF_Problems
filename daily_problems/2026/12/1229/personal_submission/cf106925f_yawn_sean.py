# Submission link: https://codeforces.com/gym/106925/submission/403873383
def main(): 
    t = II()
    outs = []
    
    rnd = rd()
    
    for _ in range(t):
        n, m = MII()
        nums = [x + rnd for x in MII()]
        
        cnt = [Counter() for _ in range(n)]
        for i in range(n): cnt[i][nums[i]] += 1
    
        to_parent = [0] * n
        parent = list(range(n))
        mx = [1] * n
        sz = [1] * n
        
        def find_parent(x):
            cur = 0
            while parent[x] != x:
                cur += to_parent[x]
                x = parent[x]
            return cur, x
        
        ans = 0
        
        for _ in range(m):
            u, v, w = MII()
            u -= 1
            v -= 1
            
            wu, pu = find_parent(u)
            wv, pv = find_parent(v)
            
            if pu == pv:
                if wv - wu != w: outs.append('-1')
                else: outs.append(f'{ans}')
            
            else:
                if sz[pu] > sz[pv]:
                    pu, pv = pv, pu
                    wu, wv = wv, wu
                    w = -w
                
                parent[pu] = pv
                to_parent[pu] = -w - wu + wv
                
                ans -= sz[pu] - mx[pu]
                ans -= sz[pv] - mx[pv]
                
                for x in cnt[pu]:
                    cnt[pv][x + (w + wu - wv)] += cnt[pu][x]
                    mx[pv] = fmax(mx[pv], cnt[pv][x + (w + wu - wv)])
                
                cnt[pu] = None
                sz[pv] += sz[pu]
                ans += sz[pv] - mx[pv]
                
                outs.append(f'{ans}')
    
    print('\n'.join(outs))