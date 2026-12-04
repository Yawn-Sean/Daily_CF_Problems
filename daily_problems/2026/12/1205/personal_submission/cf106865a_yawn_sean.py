# Submission link: https://codeforces.com/gym/106865/submission/400818809
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n, q = MII()
        s1 = [1 if c == 'A' else 0 for c in I()]
        s2 = [1 if c == 'A' else 0 for c in I()]
        
        for i in range(0, n, 2):
            s1[i] ^= 1
            s2[i] ^= 1
        
        diff = [0] * n
        
        for i in range(1, n):
            if s1[i] != s1[i - 1]:
                diff[i] -= 1
        
        for i in range(1, n):
            if s2[i] != s2[i - 1]:
                diff[i] += 1
        
        for i in range(n - 1, 0, -1):
            diff[i - 1] += diff[i]
    
        if s1[-1] != s2[-1] or max(diff) > 0:
            outs.append('NO')
        else:
            outs.append('YES')
            
            ans = 0
            pt = -1
            
            for i in range(n):
                if pt >= i and s1[pt] == s2[i]: continue
                if pt < i and s1[i] == s2[i]: continue
                
                pt = fmax(pt, i + 1)
                while s1[pt] != s2[i]: pt += 1
                ans += pt - i
            
            outs.append(f'{ans}')
        
        seg = LazySegTree(fmax, 0, add, add, 0, diff)
    
        for _ in range(q):
            ch, idx = LI()
            idx = int(idx) - 1
            
            if ch == 'X':
                w0 = 0
                w1 = 0
    
                if idx and s1[idx - 1] != s1[idx]:
                    w0 += 1
                if idx + 1 < n and s1[idx + 1] != s1[idx]:
                    w1 += 1
                
                s1[idx] ^= 1
    
                if idx and s1[idx - 1] != s1[idx]:
                    w0 -= 1
                if idx + 1 < n and s1[idx + 1] != s1[idx]:
                    w1 -= 1
                
                if w0: seg.apply(0, idx + 1, w0)
                if w1: seg.apply(0, idx + 2, w1)
            
            else:
                w0 = 0
                w1 = 0
    
                if idx and s2[idx - 1] != s2[idx]:
                    w0 -= 1
                if idx + 1 < n and s2[idx + 1] != s2[idx]:
                    w1 -= 1
                
                s2[idx] ^= 1
    
                if idx and s2[idx - 1] != s2[idx]:
                    w0 += 1
                if idx + 1 < n and s2[idx + 1] != s2[idx]:
                    w1 += 1
                
                if w0: seg.apply(0, idx + 1, w0)
                if w1: seg.apply(0, idx + 2, w1)
            
            outs.append('YES' if s1[-1] == s2[-1] and seg.all_prod() <= 0 else 'NO')
    
    print('\n'.join(outs))