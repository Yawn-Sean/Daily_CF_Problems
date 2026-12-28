# Submission link: https://codeforces.com/gym/106925/submission/403869219
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n = II()
        nums = LII()
        
        g = 0
        
        for i in range(1, n):
            g = math.gcd(g, nums[i] - nums[i - 1])
        
        if g == 0: outs.append('1')
        else:
            while g % 2 == 0: g //= 2
            outs.append(f'{(max(nums) - min(nums)) // g + 1}')
    
    print('\n'.join(outs))