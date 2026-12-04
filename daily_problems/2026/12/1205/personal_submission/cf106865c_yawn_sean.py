# Submission link: https://codeforces.com/gym/106865/submission/400812871
def main(): 
    n, m = MII()
    
    path = [[] for _ in range(n)]
    us = []
    vs = []
    
    for _ in range(m):
        u, v = GMI()
        path[u].append(v)
        path[v].append(u)
        us.append(u)
        vs.append(v)
    
    k = II()
    nodes = LGMI()
    
    vis = [0] * n
    for u in nodes:
        vis[u] = 1
    
    uf = UnionFind(n)
    
    for i in range(m):
        if vis[us[i]] or vis[vs[i]]:
            continue
        uf.merge(us[i], vs[i])
    
    components = [[] for _ in range(n)]
    
    for i in range(n):
        if not vis[i]:
            components[uf.find(i)].append(i)
    
    chosen_vis = [0] * n
    
    for c in components:
        cur = 0
        
        for u in c:
            for v in path[u]:
                if vis[v] and not chosen_vis[v]:
                    chosen_vis[v] = 1
                    cur += 1
        
        if cur == k:
            print('YES')
            print(c[0] + 1)
            
            outs = []
            new_uf = UnionFind(n)
            
            for u in c:
                for v in path[u]:
                    if not vis[v] and new_uf.merge(u, v):
                        outs.append(f'{u + 1} {v + 1}')
            
            for u in c:
                for v in path[u]:
                    if vis[v] and new_uf.merge(u, v):
                        outs.append(f'{u + 1} {v + 1}')
            
            for i in range(m):
                u, v = us[i], vs[i]
                if new_uf.merge(u, v):
                    outs.append(f'{u + 1} {v + 1}')
            
            print('\n'.join(outs))
            
            exit(0)
        
        for u in c:
            for v in path[u]:
                chosen_vis[v] = 0
    
    print('NO')