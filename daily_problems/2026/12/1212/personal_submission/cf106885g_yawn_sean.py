# Submission link: https://codeforces.com/gym/106885/submission/401656065
def main(): 
    n = II()
    nums = LII()
    
    M = 10 ** 6 + 5
    cnt = [0] * M
    
    mod = 10 ** 9 + 7
    f = Factorial(M, mod)
    
    for x in nums:
        cnt[x] += 1
    
    for i in range(1, M):
        for j in range(2 * i, M, i):
            cnt[i] += cnt[j]
    
    for i in range(M):
        cnt[i] = f.fac(n) * cnt[i] % mod * f.inv(n - cnt[i] + 1) % mod
    
    for i in range(M - 1, 0, -1):
        for j in range(2 * i, M, i):
            cnt[i] -= cnt[j]
            cnt[i] %= mod
    
    ans = 0
    for i in range(M):
        ans += cnt[i] * i
        ans %= mod
    
    print(ans)