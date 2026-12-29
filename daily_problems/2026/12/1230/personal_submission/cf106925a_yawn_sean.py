# Submission link: https://codeforces.com/gym/106925/submission/403965165
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n = II()
        path = [[] for _ in range(n)]
        
        for _ in range(n - 1):
            u, v = GMI()
            path[u].append(v)
            path[v].append(u)
        
        depth = [-1] * n
        depth[0] = 0
        
        que = [0]
        
        for u in que:
            for v in path[u]:
                if depth[v] == -1:
                    depth[v] = depth[u] ^ 1
                    que.append(v)
        
        c0 = depth.count(0)
        w0 = [i for i in range(n) if i.bit_count() % 2 == 0]
        w1 = [i for i in range(n) if i.bit_count() % 2]
        
        if len(w0) != c0: w0, w1 = w1, w0
        
        if len(w0) != c0: outs.append('-1')
        else:
            ans = [0] * n
            
            for i in range(n):
                if depth[i]: ans[i] = w1.pop()
                else: ans[i] = w0.pop()
            
            outs.append(' '.join(map(str, ans)))
    
    print('\n'.join(outs))