# Submission link: https://codeforces.com/gym/106855/submission/401163056
def main(): 
    n, m = MII()
    
    for i in range(n):
        print(*((1 << i + j) + i for j in range(m)))