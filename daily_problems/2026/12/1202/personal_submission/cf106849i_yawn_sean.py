# Submission link: https://codeforces.com/gym/106849/submission/400489456
def main(): 
    def distinct_values(lst):
        lst.sort()
        tmp = [lst[0]]
        for i in range(1, len(lst)):
            if lst[i] != tmp[-1]:
                tmp.append(lst[i])
        return tmp
    
    n = II()
    
    bound = 2 * 10 ** 9 + 5
    
    x1s = [-bound]
    y1s = [-bound]
    x2s = [bound]
    y2s = [bound]
    
    for _ in range(n):
        x1, y1, x2, y2 = MII()
        x1s.append(x1)
        y1s.append(y1)
        x2s.append(x2)
        y2s.append(y2)
    
    q = II()
    xs = []
    ys = []
    rs = []
    
    for _ in range(q):
        x, y, r = MII()
        xs.append(x)
        ys.append(y)
        rs.append(r)
    
    tmpxs = distinct_values(x1s + x2s + xs)
    kx = len(tmpxs)
    
    def posx(v): return bisect.bisect_left(tmpxs, v)
    
    tmpys = distinct_values(y1s + y2s + ys)
    ky = len(tmpys)
    
    def posy(v): return bisect.bisect_left(tmpys, v)
    
    adds = [[] for _ in range(kx)]
    removes = [[] for _ in range(kx)]
    
    seg = SegTree(fmax, -inf, ky)
    
    for i in range(n + 1):
        adds[posx(x1s[i])].append(i)
        removes[posx(x2s[i])].append(i)
    
    queries = [[] for _ in range(kx)]
    
    for i in range(q):
        queries[posx(xs[i])].append(i)
    
    parent = [-1] * (n + 1)
    pos_query = [0] * q
    
    for i in range(kx):
        for j in adds[i]:
            p = posy(y1s[j])
            if j:
                l = seg.min_left(p, lambda x: x // (n + 1) <= y2s[j]) - 1
                parent[j] = seg.get(l) % (n + 1)
            seg.set(p, y2s[j] * (n + 1) + j)
        
        for j in queries[i]:
            p = posy(ys[j])
            l = seg.min_left(p, lambda x: x // (n + 1) < ys[j]) - 1
            pos_query[j] = seg.get(l) % (n + 1)
        
        for j in removes[i]:
            seg.set(posy(y1s[j]), -inf)
    
    nth_parent = [[-1] * (n + 1) for _ in range(20)]
    nth_parent[0] = parent
    
    for i in range(19):
        for j in range(n + 1):
            if nth_parent[i][j] >= 0:
                nth_parent[i + 1][j] = nth_parent[i][nth_parent[i][j]]
    
    def isin(i, u, r):
        return x1s[u] <= xs[i] - r and xs[i] + r <= x2s[u] and y1s[u] <= ys[i] - r and ys[i] + r <= y2s[u]
    
    for i in range(q):
        u = pos_query[i]
        
        if isin(i, u, rs[i]): continue
        
        for j in range(19, -1, -1):
            nu = nth_parent[j][u]
            if nu >= 0 and not isin(i, nu, rs[i]):
                u = nu
            
        pos_query[i] = parent[u]
    
    print('\n'.join(str(x) if x else '*' for x in pos_query))