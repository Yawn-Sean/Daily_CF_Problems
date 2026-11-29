# Submission link: https://codeforces.com/gym/106849/submission/400274336
def main(): 
    n = II()
    ws = LII()
    path = [[] for _ in range(n)]
    
    for _ in range(n - 1):
        u, v = GMI()
        path[u].append(v)
        path[v].append(u)
    
    parent = [-1] * n
    que = [0]
    
    for u in que:
        for v in path[u]:
            if parent[u] != v:
                parent[v] = u
                que.append(v)
    
    cur = inf
    cnt = 0
    
    dp = [n] * n
    cnts = [1] * n
    
    for i in range(n):
        if ws[i]:
            dp[i] = 0
    
    for u in reversed(que):
        if u:
            p = parent[u]
            
            ncur = dp[p] + dp[u] + 1
            if ncur < cur:
                cur = ncur
                cnt = cnts[p] * cnts[u]
            elif ncur == cur:
                cnt += cnts[p] * cnts[u]
            
            nd = dp[u] + 1
            if nd < dp[p]:
                dp[p] = nd
                cnts[p] = cnts[u]
            elif nd == dp[p]:
                dp[p] = nd
                cnts[p] += cnts[u]
    
    print(cur, cnt)