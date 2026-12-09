# Submission link: https://codeforces.com/gym/106881/submission/401428728
def main(): 
    n, m = MII()
    nums = LII()
    
    for i in range(n - 1, 0, -1):
        nums[i] -= nums[i - 1]
    
    for i in range(n - 1):
        if 2 * nums[i] >= m:
            exit(print('impossible'))
    
    if 2 * nums[-1] > m:
        exit(print('impossible'))
    
    ans = 2 * nums[-1]
    
    for i in range(n - 2, -1, -1):
        w = m - 2 * nums[i]
        total = (ans + w - 1) // w
        
        ans = ans + 2 * total * nums[i]
        if ans > 10 ** 9:
            exit(print('many'))
    
    print(ans)