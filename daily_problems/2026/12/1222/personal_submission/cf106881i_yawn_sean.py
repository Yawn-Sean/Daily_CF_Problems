# Submission link: https://codeforces.com/gym/106881/submission/403070977
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n = II()
        nums = LII()
        
        f = [0] * n
        stk = []
        
        for i in range(n):
            cur = nums[i] - i
            sz = 1
            
            while stk:
                cur1, sz1 = stk[-1]
                
                if cur1 * sz > cur * sz1:
                    cur += cur1
                    sz += sz1
                    stk.pop()
                else:
                    break
            
            stk.append((cur, sz))
            f[i] = (cur + sz - 1) // sz + i
        
        pt = 0
        
        ans = [0] * n
        
        for i in range(n):
            while pt < n and nums[i] + n - 1 >= f[pt]:
                pt += 1
            ans[i] = n - pt + 1
        
        outs.append(' '.join(map(str, ans)))
    
    print('\n'.join(outs))