# Submission link: https://codeforces.com/gym/105712/submission/403157638
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n, m = MII()
        path = [[] for _ in range(n)]
        
        for _ in range(m):
            u, v = GMI()
            path[u].append(v)
        
        vis = [0] * n
        u, v = -1, -1
        
        for i in range(n):
            for j in path[i]:
                vis[j] = 1
            
            for j in range(i + 1, n):
                if not vis[j]:
                    u, v = i, j
                    break
            
            if u != -1: break
            
            for j in path[i]:
                vis[j] = 0
        
        if u == -1: outs.append('No')
        else:
            outs.append('Yes')
            ans = [0] * n
            cur = 3
            
            for i in range(n):
                if i != u and i != v:
                    ans[i] = cur
                    cur += 1
            
            ans[u] = 1
            ans[v] = 2
            
            outs.append(' '.join(map(str, ans)))
            
            ans[u] = 2
            ans[v] = 1
            
            outs.append(' '.join(map(str, ans)))
    
    print('\n'.join(outs))