# Submission link: https://codeforces.com/gym/106895/submission/402562702
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n = II()
        
        guess = [set() for _ in range(n)]
        c1 = [0] * n
        cnt = Counter()
        
        for i in range(n):
            x, y = GMI()
            if x > y: x, y = y, x
            guess[i] = {x, y}
            c1[x] += 1
            c1[y] += 1
            cnt[(x, y)] += 1
        
        pairs = []
        
        for x, y in cnt:
            if cnt[(x, y)] == 1 and c1[x] + c1[y] == n - 1 and y not in guess[x] and x not in guess[y]:
                pairs.append((x, y))
        
        pairs.sort()
        
        outs.append(f'{len(pairs)}')
        for x, y in pairs:
            outs.append(f'{x + 1} {y + 1}')
    
    print('\n'.join(outs))