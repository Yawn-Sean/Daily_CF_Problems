# Submission link: https://codeforces.com/gym/105712/submission/403330399
def main(): 
    t = II()
    outs = []
    
    mod = 10 ** 9 + 7
    
    for _ in range(t):
        n = II()
        s = I()
        
        pw2 = [1] * (n + 1)
        
        for i in range(n):
            pw2[i + 1] = pw2[i] * 2 % mod
    
        ans = pw2[n]
        
        cl = 0
        cr = s[1:].count('R')
        
        ans -= pw2[cr]
        ans %= mod
        
        for i in range(n - 1):
            if s[i + 1] == 'R': cr -= 1
            if s[i] == 'L':
                ans -= pw2[cl + cr]
                ans %= mod
                cl += 1
        
        outs.append(f'{ans}')
    
    print('\n'.join(outs))