# Submission link: https://codeforces.com/gym/106849/submission/400389156
def main(): 
    n, m, x, y = MII()
    
    mod = 998244353
    
    fac = Factorial(2 * 10 ** 4, mod)
    
    def f(total_steps, x, bound):
        dp = [0] * (x + 1)
        dp[0] = 1
    
        for total_step in range(total_steps):
            ndp = [0] * (x + 1)
    
            for i in range(x + 1):
                if dp[i]:
                    cur_x = total_step - i * 2
                    if cur_x and i + 1 <= x:
                        ndp[i + 1] += dp[i]
                        ndp[i + 1] %= mod
                    if cur_x + 1 < bound:
                        ndp[i] += dp[i]
                        ndp[i] %= mod
            
            dp = ndp
    
        return dp[x]
    
    print(f(n - 1 + 2 * x, x, n) * f(m - 1 + 2 * y, y, m) % mod * fac.combi(n + m - 2 + 2 * x + 2 * y, n - 1 + 2 * x) % mod)