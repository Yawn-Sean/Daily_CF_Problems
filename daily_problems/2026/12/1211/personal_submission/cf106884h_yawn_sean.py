# Submission link: https://codeforces.com/gym/106884/submission/401546224
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        l, r = MII()
        
        w = math.isqrt(l)
        if w * w < l: w += 1
        
        ans = fmax(0, w * w - r) + 1
        if r - l > 1:
            ans = fmin(ans, 3)
        outs.append(ans)
    
    print('\n'.join(map(str, outs)))