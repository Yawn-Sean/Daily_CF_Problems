# Submission link: https://codeforces.com/gym/106884/submission/403072483
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n = II()
        p = LGMI()
        cs = LII()
        
        vis = [0] * n
        
        total = n
        for i in range(n):
            if not vis[i]:
                total -= 1
                while not vis[i]:
                    vis[i] = 1
                    i = p[i]
        
        diff = 0
        
        for i in range(n):
            if cs[i] != cs[p[i]]:
                diff += 1
        
        outs.append(f'{total + diff // 2}')
    
    print('\n'.join(outs))