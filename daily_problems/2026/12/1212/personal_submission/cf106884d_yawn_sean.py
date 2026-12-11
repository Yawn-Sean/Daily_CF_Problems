# Submission link: https://codeforces.com/gym/106884/submission/401649691
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n, k = MII()
        nums = LII()
        
        dp = [0] * (k + 1)
        dp[1] = 1
        
        nums.sort()
        
        def solve(v, c):
            if v <= 1: return 
            for i in range(k // v * v, 0, -v):
                w = i 
                for _ in range(c):
                    if w % v == 0:
                        w //= v
                        if dp[w]:
                            dp[i] = 1
                            break
                    else:
                        break
        
        v, c = 0, 0
        for x in nums:
            if x == v: c += 1
            else:
                solve(v, c)
                v, c = x, 1
        
        solve(v, c)
        
        outs.append(max(i for i in range(k + 1) if dp[i]))
    
    print('\n'.join(map(str, outs)))