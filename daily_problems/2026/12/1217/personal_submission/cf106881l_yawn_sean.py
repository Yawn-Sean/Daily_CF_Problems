# Submission link: https://codeforces.com/gym/106881/submission/402404028
def main(): 
    n, m = MII()
    
    s1 = LII()
    s2 = LII()
    
    l = n + m + fmax(n, m)
    
    for i in range(n, l): s1.append(s1[i - n])
    for i in range(m, l): s2.append(s2[i - m])
    
    w = s1 + [-1] + [9 - x for x in s2]
    
    sa = suffix_array(w)
    lcp = construct_lcp(w, sa)
    
    totlen = len(sa)
    pos = [0] * totlen
    
    for i in range(totlen):
        pos[sa[i]] = i
    
    seg = SegTree(fmin, totlen, lcp)
    
    q = II()
    outs = []
    
    for _ in range(q):
        w = II() - 1
        
        a = w % n
        b = w % m
        
        ans = s1[a] + s2[b]
        
        left = pos[(a + 1) % n]
        right = pos[l + 1 + (b + 1) % m]
        if left > right: left, right = right, left
        
        res = seg.prod(left, right)
        pa = (a + 1 + res) % n
        pb = (b + 1 + res) % m
        
        if s1[pa] + s2[pb] >= 10: ans += 1
        
        outs.append(f'{ans % 10}')
    
    print('\n'.join(outs))