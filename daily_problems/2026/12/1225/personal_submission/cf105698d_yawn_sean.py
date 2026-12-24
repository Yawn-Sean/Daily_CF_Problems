# Submission link: https://codeforces.com/gym/105698/submission/403403236
def main(): 
    n, q = MII()
    p = LII()
    
    ls = [0] * n
    
    stk = [-1]
    
    for i in range(n):
        while stk[-1] != -1 and p[stk[-1]] < p[i]:
            stk.pop()
        ls[i] = stk[-1] + 1
        stk.append(i)
    
    rs = [0] * n
    
    stk = [n]
    
    for i in range(n - 1, -1, -1):
        while stk[-1] != n and p[stk[-1]] < p[i]:
            stk.pop()
        rs[i] = stk[-1]
        stk.append(i)
    
    vls = []
    vrs = []
    
    for _ in range(q):
        l, r = GMI()
        vls.append(l)
        vrs.append(r)
    
    ans = [0] * q
    
    to_answer = lst_lst(n)
    
    for i in range(q):
        to_answer.append(vrs[i], i)
    
    fen_sum = FenwickTree(n + 1)
    fen_cnt = FenwickTree(n + 1)
    
    for i in range(n):
        fen_sum.add(ls[i], ls[i])
        fen_cnt.add(ls[i], 1)
        
        for idx in to_answer.iterate(i):
            s = fen_sum.rsum(vls[idx] + 1, n)
            c = fen_cnt.rsum(vls[idx] + 1, n)
            
            ans[idx] -= s + (vrs[idx] - vls[idx] + 1 - c) * vls[idx]
    
    to_answer = lst_lst(n)
    
    for i in range(q):
        to_answer.append(vls[i], i)
    
    fen_sum = FenwickTree(n + 1)
    fen_cnt = FenwickTree(n + 1)
    
    for i in range(n - 1, -1, -1):
        fen_sum.add(rs[i], rs[i])
        fen_cnt.add(rs[i], 1)
        
        for idx in to_answer.iterate(i):
            s = fen_sum.rsum(0, vrs[idx])
            c = fen_cnt.rsum(0, vrs[idx])
            
            ans[idx] += s + (vrs[idx] - vls[idx] + 1 - c) * (vrs[idx] + 1)
            ans[idx] -= vrs[idx] - vls[idx] + 1
    
    print('\n'.join(map(str, ans)))