# Submission link: https://codeforces.com/gym/106881/submission/401540636
def main(): 
    n = II()
    nums = LII()
    
    st = [[0] * n for _ in range(20)]
    st[0] = nums[:]
    
    for i in range(19):
        w = 1 << i
        for j in range(n):
            st[i + 1][j] = st[i][j]
            if j + w < n:
                st[i + 1][j] = fmax(st[i + 1][j], st[i][j + w])
    
    st_acc = [[0] * (n + 1) for _ in range(20)]
    
    for i in range(20):
        w = 1 << i
        for j in range(n):
            st_acc[i][j + 1] = st[i][j]
            if j + 1 >= w: st_acc[i][j + 1] += st_acc[i][j + 1 - w]
    
    def query(l, r):
        r += 1
        w = (r - l).bit_length() - 1
        return fmax(st[w][l], st[w][r - (1 << w)])
    
    q = II()
    outs = []
    
    for _ in range(q):
        l, r = GMI()
        
        ans = 0
        
        wl, wr = l, r
        vl, vr = -1, -1
        sz = 1
        bit = 0
        
        while wl <= wr:
            bit += 1
            
            tot = (wr - wl + 1) // sz
            x, y = divmod(tot, 2)
            
            if x: ans += st_acc[bit][wl + 2 * (x - 1) * sz + 1] - st_acc[bit][fmax(0, wl + 1 - 2 * sz)]
            
            if y % 2 == 1 and vl == -1:
                y = 0
                wr -= sz
                vl, vr = wr + 1, r
            
            if wl > wr: break
            
            if y == 0:
                if vl != -1:
                    vr = wl + 2 * sz - 1
                    ans += query(vl, vr) if vl <= vr else fmax(query(vl, r), query(l, vr))
                    wl += 2 * sz
            
            else:
                wr -= sz
                vl = wr + 1
                ans += query(vl, vr) if vl <= vr else fmax(query(vl, r), query(l, vr))
    
            sz *= 2
        
        outs.append(ans)
    
    print('\n'.join(map(str, outs)))