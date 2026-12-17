# Submission link: https://codeforces.com/gym/106905/submission/402566759
def main(): 
    t = II()
    outs = []
    
    M = 10 ** 6
    
    for _ in range(t):
        n, m, times = MII()
        nums = LII()
        
        path = [[] for _ in range(n)]
        
        for _ in range(m):
            u, v, w = MII()
            u -= 1
            v -= 1
            path[u].append(w * n + v)
        
        dis = [inf] * n
        dis[0] = 0
        
        pq = [0]
        
        while pq:
            d, u = divmod(heappop(pq), n)
            
            if dis[u] == d:
                for msk in path[u]:
                    w, v = divmod(msk, n)
                    nd = d + w
                    if dis[v] > nd:
                        dis[v] = nd
                        heappush(pq, nd * n + v)
        
        if dis[-1] == inf: outs.append('-1')
        else:
            st_range = list(range(n))
            
            st_range.sort(key=lambda x: dis[x])
            st_range.sort(key=lambda x: nums[x])
            
            lines = []
            
            for i in st_range:
                k, b = nums[i], dis[i]
                while len(lines) > 1:
                    k1, b1 = lines[-2]
                    k2, b2 = lines[-1]
                    if (b - b1) * (k - k2) >= (b - b2) * (k - k1):
                        lines.pop()
                    else:
                        break
                lines.append((k, b))
            
            ans = dis[n - 1]
            
            for _ in range(times):
                l, r = 0, len(lines) - 1
                
                while l < r:
                    mid = (l + r) // 2
                    
                    k1, b1 = lines[mid]
                    k2, b2 = lines[mid + 1]
                    
                    if k1 / M * ans + b1 > k2 / M * ans + b2: l = mid + 1
                    else: r = mid
                
                k, b = lines[l]
                ans = k / M * ans + b
            
            outs.append(f'{ans:.10f}')
    
    print('\n'.join(outs))