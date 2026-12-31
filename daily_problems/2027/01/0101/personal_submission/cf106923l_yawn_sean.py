# Submission link: https://codeforces.com/gym/106923/submission/404183651
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n, q = MII()
        nums = LII()
        
        for i in range(n):
            nums[i] -= 2 * i
        
        seg = SegTree(fmin, inf, nums)
        
        for _ in range(q):
            k, s = MII()
            k -= 1
            
            outs.append(f'{s + 2 * k + seg.prod(k, fmin(n, k + s + 1))}')
    
    print('\n'.join(outs))