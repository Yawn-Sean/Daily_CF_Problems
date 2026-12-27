# Submission link: https://codeforces.com/gym/106927/submission/403811368
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n, x = MII()
        
        if x == 0: outs.append('0')
        elif x == 1: 
            outs.append('1')
            outs.append('1')
        elif x.bit_length() > n.bit_length():
            outs.append('-1')
        else:
            ans = []
            
            if x % 4 == 1 or x % 4 == 2:
                x ^= 1
                ans.append(1)
            
            w = 1 << x.bit_length() - 1
            
            if x % 4 == 0:
                if x <= n:
                    ans.append(x)
                else:
                    ans.append(w)
                    ans.append(x - w)
            else:
                if x - 1 <= n:
                    ans.append(x - 1)
                else:
                    ans.append(w)
                    ans.append(x - w - 1)
            
            outs.append(f'{len(ans)}')
            outs.append(' '.join(map(str, ans)))
    
    print('\n'.join(outs))