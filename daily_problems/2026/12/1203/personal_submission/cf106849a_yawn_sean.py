# Submission link: https://codeforces.com/gym/106849/submission/400593340
def main(): 
    n = II()
    
    if n % 4: cols = [(i + 1) // 2 % 2 + 1 for i in range(n)]
    else: cols = [i // 2 % 2 + 1 for i in range(n)]
    
    print(2)
    print(*cols, flush=True)
    
    q = II()
    
    for _ in range(q):
        m, *vals = MII()
        
        cur = 1
        mn = 0
        mx = 1
        dx = 1
        
        for i in range(2, m):
            if vals[i] == vals[i - 2]: dx = -dx
            cur += dx
            mn = fmin(mn, cur)
            mx = fmax(mx, cur)
        
        ans = []
        start = -mn
    
        for (x, dx) in [(start, 1), (n - 1 - start, -1)]:
            pos = [x, x + dx]
            cur = x + dx
            
            for i in range(2, m):
                if vals[i] == vals[i - 2]: dx = -dx
                cur += dx
                pos.append(cur)
            
            if all(cols[pos[i]] == vals[i] for i in range(m)):
                ans = pos
        
        print(*(x + 1 for x in ans), flush=True)