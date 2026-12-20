# Submission link: https://codeforces.com/gym/106895/submission/402947453
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        s = I()
        outs.append('NO' if int(s[-1]) % 2 or sum(map(int, s)) % 3 else 'YES')
    
    print('\n'.join(outs))