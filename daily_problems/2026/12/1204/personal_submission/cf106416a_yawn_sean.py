# Submission link: https://codeforces.com/gym/106416/submission/400710204
def main(): 
    n, l = MII()
    v1 = LII()
    v2 = LII()
    
    flg = True
    st_range = sorted(range(n), key=lambda x: v1[x])
    
    for i in range(1, n):
        if v1[st_range[i]] == v1[st_range[i - 1]]:
            flg = False
    
        if v2[st_range[i]] < v2[st_range[0]]:
            v2[st_range[i]] += l
        
        if v2[st_range[i]] <= v2[st_range[i - 1]]:
            flg = False
    
    if not flg:
        print('*')
    else:
        print(min(max(abs(v2[i] + dx * l - v1[i]) for i in range(n)) for dx in range(-1, 2)))