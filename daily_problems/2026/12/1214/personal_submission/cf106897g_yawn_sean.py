# Submission link: https://codeforces.com/gym/106897/submission/401970958
def main(): 
    outs = []
    
    for _ in range(t):
        a, b = MII()
        if a > b: a, b = b, a
        
        ans = 2
        if a == 1:
            if b == 2: ans += 1
        else:
            if a == 2: ans += 1
            if b == 2: ans += 1
            if a == b: ans += 2
            elif b == a + 1: ans += 1
            
        outs.append(f'{a * (a + 1) // 2 + b * (b + 1) // 2} {ans}')
    
    print('\n'.join(outs))