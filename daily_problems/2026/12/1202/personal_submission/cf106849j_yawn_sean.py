# Submission link: https://codeforces.com/gym/106849/submission/400483070
def main(): 
    n, m = MII()
    if fmin(n, m) <= 2: print('*')
    elif n != m: print(1, 1)
    elif n <= 4: print('*')
    else: print(1, 2)