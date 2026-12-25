# Submission link: https://codeforces.com/gym/105712/submission/403570781
def main(): 
    t = II()
    outs = []
    
    mod = 10 ** 9 + 7
    
    for _ in range(t):
        n, m, k = MII()
        
        ans = 0
        if n >= 2 * k:
            ans += (n - 2 * k + 1) * (n - 2 * k + 2) % mod * (m - k + 1) % mod * (m - k + 1) % mod
        if m >= 2 * k:
            ans += (m - 2 * k + 1) * (m - 2 * k + 2) % mod * (n - k + 1) % mod * (n - k + 1) % mod
        if n >= 2 * k and m >= 2 * k:
            ans -= (n - 2 * k + 1) * (n - 2 * k + 2) % mod * (m - 2 * k + 1) % mod * (m - 2 * k + 2) % mod
        
        outs.append(ans % mod)
    
    print('\n'.join(map(str, outs)))