# Submission link: https://codeforces.com/gym/106881/submission/401269229
def main(): 
    def query(x):
        print('query', x, flush=True)
        return II()
        
    n = II()
    
    ans = [query(0)]
    cur = 0
    
    for i in range(n - 1):
        l, r = 1, 32
        
        while l <= r:
            mid = (l + r) // 2
            if query(cur | ((1 << mid) - 1)) != ans[-1]:
                r = mid - 1
            else:
                l = mid + 1
        
        cur &= ~((1 << r) - 1)
        cur |= 1 << r
        ans.append(query(cur))
    
    print('answer', ' '.join(map(str, ans)))