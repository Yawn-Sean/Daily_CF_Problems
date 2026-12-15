# Submission link: https://codeforces.com/gym/106825/submission/402237272
def main(): 
    n = II()
    nums = LII()
    m = II()
    
    if max(nums) >= m:
        print(-1)
    else:
        l, r = 0, max(nums) - 1
        
        while l <= r:
            mid = (l + r) // 2
            
            w = mid
            for x in nums:
                w += fmax(x - mid, 0)
            
            if w >= m: l = mid + 1
            else: r = mid - 1
        
        print(r)