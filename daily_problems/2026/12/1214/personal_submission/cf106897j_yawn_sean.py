# Submission link: https://codeforces.com/gym/106897/submission/401970473
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n = II()
        ls = []
        rs = []
        
        for _ in range(n):
            l, r = GMI()
            ls.append(l)
            rs.append(r)
        
        dp = [[0] * (2 * n) for _ in range(2 * n)]
        
        for i in range(n - 1, -1, -1):
            for l in range(ls[i] + 1):
                for r in range(rs[i], 2 * n):
                    if l > r: break
                    for sep in range(ls[i], rs[i] + 1):
                        w = 1
                        if l < sep: w += dp[l][sep - 1]
                        if sep < r: w += dp[sep + 1][r]
                        dp[l][r] = fmax(dp[l][r], w)
        
        outs.append(max(max(x) for x in dp))
    
    print('\n'.join(map(str, outs)))