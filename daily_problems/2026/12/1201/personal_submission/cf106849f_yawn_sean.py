# Submission link: https://codeforces.com/gym/106849/submission/400389622
def main(): 
    n = II()
    nums = LII()
    
    pos = [[] for _ in range(n + 1)]
    
    for i in range(n):
        pos[nums[i]].append(i)
    
    ans = n
    cur = sum(nums[i] != nums[i - 1] for i in range(1, n))
    
    for i in range(n + 1):
        w = cur
        last = -1
        
        for p in pos[i]:
            if p and nums[p - 1] != nums[p]:
                last = nums[p - 1]
                w -= 1
            if p + 1 < n and nums[p + 1] != nums[p]:
                w -= 1
                if last != -1 and nums[p + 1] != last:
                    w += 1
        
        ans = fmin(ans, w)
    
    print(ans)