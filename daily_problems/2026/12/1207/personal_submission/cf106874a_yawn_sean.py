# Submission link: https://codeforces.com/gym/106874/submission/401078280
def main(): 
    n, q = MII()
    s = [int(c) for c in I()]
    
    next_pos = [n + 1] * (n + 2)
    
    cur = 0
    cnt = 0
    
    for i in range(n - 1, -1, -1):
        if s[i] == cur:
            cnt += 1
        else:
            cur = s[i]
            cnt = 1
        
        if cnt >= cur:
            next_pos[i] = i + cur
    
    path = [[] for _ in range(n + 2)]
    
    for i in range(n + 1):
        path[next_pos[i]].append(i)
    
    ls = [0] * (n + 2)
    rs = [0] * (n + 2)
    tmstamp = 0
    
    stk = [n + 1]
    
    while stk:
        u = stk.pop()
        if u >= 0:
            ls[u] = tmstamp
            tmstamp += 1
            stk.append(~u)
            
            for v in path[u]:
                stk.append(v)
        
        else:
            rs[~u] = tmstamp
    
    outs = []
    
    for _ in range(q):
        l, r = MII()
        l -= 1
        
        outs.append('YES' if ls[r] <= ls[l] and rs[l] <= rs[r] else 'NO')
    
    print('\n'.join(outs))