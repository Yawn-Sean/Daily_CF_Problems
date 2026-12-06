# Submission link: https://codeforces.com/gym/106874/submission/401050588
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n = II()
        outs.append(f'{n // 2} {n}')
    
    print('\n'.join(outs))