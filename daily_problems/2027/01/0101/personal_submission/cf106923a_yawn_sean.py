# Submission link: https://codeforces.com/gym/106923/submission/404183061
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n = II()
        nums = LII()
        
        acc = list(accumulate(nums, initial=0))
        
        dp = [[0] * n for _ in range(n)]
        
        for l in range(n - 2, -1, -1):
            for r in range(l + 1, n):
                dp[l][r] = fmax(dp[l + 1][r] + abs(acc[r + 1] - acc[l + 1] - nums[l]), dp[l][r - 1] + abs(acc[r] - acc[l] - nums[r]))
        
        outs.append(f'{dp[0][n - 1]}')
    
    print('\n'.join(outs))