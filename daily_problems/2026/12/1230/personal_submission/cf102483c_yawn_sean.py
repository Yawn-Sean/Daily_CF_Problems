# Submission link: https://codeforces.com/gym/102483/submission/403857029
def main(): 
    n = II()
    path = [[] for _ in range(n)]
    
    for _ in range(n - 1):
        u, v = GMI()
        path[u].append(v)
        path[v].append(u)
    
    xs, ys = [0] * n, [0] * n
    
    cnt = 0
    deg = math.pi / 2 / n
    
    def dfs(u, p):
        global cnt
        
        for v in path[u]:
            if v != p:
                dx = math.cos(cnt * deg)
                dy = math.sin(cnt * deg)
                cnt += 1
                xs[v] = xs[u] + dx
                ys[v] = ys[u] + dy
                dfs(v, u)
    
    dfs(0, -1)
    
    print('\n'.join(f'{xs[i]} {ys[i]}' for i in range(n)))