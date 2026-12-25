# Submission link: https://codeforces.com/gym/105698/submission/403576224
def main(): 
    n = II()
    z = LII()
    
    rnd = rd()
    
    uf = UnionFind(n)
    
    z[0] = 0
    
    tmp = []
    
    j = 0
    for i in range(1, n):
        w = 0 if j + z[j] <= i else min(j + z[j] - i, z[i - j])
        while w < z[i]:
            uf.merge(w, i + w)
            w += 1
        if i + z[i] < n:
            tmp.append((z[i], i + z[i]))
        if j + z[j] < i + z[i]:
            j = i
    
    s = [uf.find(i) for i in range(1, n)]
    not_good = set()
    
    for u, v in tmp:
        u = uf.find(u)
        v = uf.find(v)
        if u > v: u, v = v, u
        not_good.add((u * n + v) ^ rnd)
    
    z = [0] * (n - 1)
    tmp = [0] * (n - 1)
    
    j = 0
    for i in range(1, n - 1):
        z[i] = 0 if j + z[j] <= i else min(j + z[j] - i, z[i - j])
        while i + z[i] < n - 1 and s[z[i]] == s[i + z[i]]:
            z[i] += 1
        if i + z[i] < n - 1:
            u = s[z[i]]
            v = s[i + z[i]]
            if u > v: u, v = v, u
            if (u * n + v) ^ rnd not in not_good:
                tmp[i] = 1
        if i + z[i] > j + z[j]: j = i
    
    for i in range(n - 1):
        if tmp[i]:
            z[i] = -1
    
    z[0] = n - 1
    print(' '.join(map(str, z)))