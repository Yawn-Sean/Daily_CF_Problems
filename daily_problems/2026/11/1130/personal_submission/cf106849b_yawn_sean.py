# Submission link: https://codeforces.com/gym/106849/submission/400273953
def main(): 
    from fractions import Fraction
    
    n, d = MII()
    
    k1 = []
    k2 = []
    ws = []
    
    for _ in range(n):
        x, y, w = MII()
        k1.append(Fraction(y, x))
        k2.append(Fraction(y, d - x))
        ws.append(w)
    
    st_range1 = sorted(range(n), key=lambda x: k1[x])
    st_range2 = sorted(range(n), key=lambda x: k2[x])
    
    pos1 = [0] * n
    for i in range(n):
        pos1[st_range1[i]] = i
    
    p = [0] * n
    
    for i in range(n):
        p[i] = pos1[st_range2[i]]
    
    ans = 0
    fen = FenwickTree(n)
    
    for i in p:
        ans += ws[st_range1[i]] * fen.rsum(i, n - 1)
        fen.add(i, ws[st_range1[i]])
    
    print(ans)