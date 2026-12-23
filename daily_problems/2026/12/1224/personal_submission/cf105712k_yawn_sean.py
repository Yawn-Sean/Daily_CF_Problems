# Submission link: https://codeforces.com/gym/105712/submission/403332831
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n = II()
        parent = [-1] + LGMI()
        
        c0 = [0] * n
        dp = [0] * n
        
        for i in range(n - 1, 0, -1):
            if dp[i] == 0:
                dp[parent[i]] = 1
                c0[parent[i]] += 1
        
        w0 = dp.count(0)
        w1 = dp.count(1)
        
        changeable = [0] * n
        changeable[0] = 1
        
        for i in range(1, n):
            if changeable[parent[i]] and ((dp[i] == 0 and c0[parent[i]] == 1) or (dp[i] == 1 and dp[parent[i]] == 0)):
                changeable[i] = 1
        
        ans = 0
    
        if dp[0]:
            for i in range(n):
                if changeable[i] and dp[i] == 0:
                    ans += w1
                else:
                    ans += n
        else:
            for i in range(n):
                if changeable[i] and dp[i] == 0:
                    ans += w0
        
        outs.append(f'{ans}')
    
    print('\n'.join(outs))