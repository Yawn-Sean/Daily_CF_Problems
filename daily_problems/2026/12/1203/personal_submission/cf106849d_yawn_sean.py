# Submission link: https://codeforces.com/gym/106849/submission/400590780
def main(): 
    s = [int(c) for c in I()]
    n = len(s)
    
    cur = sum(s)
    mn = n
    mx = 0
    
    for i in range(n):
        if s[i]: cur -= 1
        else: cur += 1
        s[i] ^= 1
        
        w = cur if i % 2 else n - cur
        mn = fmin(mn, w)
        mx = fmax(mx, w)
    
    print(mn, mx)