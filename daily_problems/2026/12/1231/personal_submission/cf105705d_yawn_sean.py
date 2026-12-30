# Submission link: https://codeforces.com/gym/105705/submission/404111288
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n = II()
        nums = LII()
        
        path = [[] for _ in range(n)]
        for _ in range(n - 1):
            u, v = GMI()
            path[u].append(v)
            path[v].append(u)
        
        dis = [-1] * n
        que = []
        
        for i in range(n):
            for j in path[i]:
                if nums[i] != nums[j]:
                    dis[i] = 1
                    que.append(i)
                    break
        
        for u in que:
            for v in path[u]:
                if dis[v] == -1:
                    dis[v] = dis[u] + 1
                    que.append(v)
        
        outs.append(' '.join(map(str, dis)))
    
    print('\n'.join(outs))