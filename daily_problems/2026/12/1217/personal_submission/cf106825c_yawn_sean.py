# Submission link: https://codeforces.com/gym/106825/submission/402403256
def main(): 
    n, m = MII()
    
    uf = UnionFind(n + m)
    
    idx = -1
    
    for i in range(n + m):
        x = i % n
        y = n + i % m
        
        if uf.merge(x, y):
            idx = i
    
    uf.init()
    
    for i in range(idx):
        x = i % n
        y = n + i % m
        
        uf.merge(x, y)
    
    y = uf.find(n + idx % m)
    
    print(''.join('a' if uf.find(i) != y else 'b' for i in range(n)))
    print(''.join('a' if uf.find(n + i) != y else 'b' for i in range(m)))