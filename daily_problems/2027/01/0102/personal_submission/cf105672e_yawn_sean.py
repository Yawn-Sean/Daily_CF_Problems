# Submission link: https://codeforces.com/gym/105672/submission/404271707
def main(): 
    def query1(x, y):
        print(1, x, y, flush=True)
        return II()
    
    def query2(x, y, z):
        print(2, x, y, z, flush=True)
        return II()
    
    def answer(ans):
        print('!', ' '.join(map(str, ans)), flush=True)
    
    t = II()
    
    for _ in range(t):
        n = II()
        
        l, r = 1, 2
        
        for i in range(3, n + 1):
            if query2(l, i, r): continue
            elif query2(l, r, i): r = i
            else: l = i
        
        if not query1(l, r):
            l, r = r, l
        
        ans = [l, r]
        
        for i in range(1, n + 1):
            if i != l and i != r:
                left, right = 0, len(ans) - 1
                while left <= right:
                    mid = (left + right) // 2
                    if query2(ans[0], i, ans[mid]):
                        right = mid - 1
                    else:
                        left = mid + 1
                ans[left:left] = [i]
        
        answer(ans)