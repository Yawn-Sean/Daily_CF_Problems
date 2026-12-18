# Submission link: https://codeforces.com/gym/106905/submission/402687704
def main(): 
    t = II()
    outs = []
    
    mod = 998244353
    
    for _ in range(t):
        n, k = MII()
        p = LGMI()
        
        pos = [0] * n
        
        for i in range(n):
            pos[p[i]] = i
        
        def f(k):
            ans = 0
            to_use = [1] * n
            
            for i in range(n):
                v1 = 1
                v2 = 1
                
                vals = [i for i in range(n) if to_use[i]]
                
                for j in range(n - i):
                    c = fmax(0, fmin(vals[j] + k, n - 1) - i + 1 - j)
                    v1 = v1 * c % mod
                    
                    if vals[j] < p[i]:
                        c = fmax(c - 1, 0)
                    v2 = v2 * c % mod
                
                ans += v1 - v2
                ans %= mod
                
                if pos[p[i]] > p[i] + k:
                    break
                
                to_use[p[i]] = 0
            
            return ans
        
        outs.append((f(k) - f(k - 1)) % mod)
    
    print('\n'.join(map(str, outs)))