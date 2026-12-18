# Submission link: https://codeforces.com/gym/106905/submission/402683856
def main(): 
    n = II()
    s = I()
    
    l = 0
    r = 0
    pt = 0
    
    pos = [pt]
    
    for i in range(1, n):
        if s[i] == s[i - 1]: pt ^= 1
        else: pt = 2 * pt - (pt ^ 1)
        l = fmin(l, pt)
        r = fmax(r, pt)
        pos.append(pt)
    
    print(r - l + 1)
    print(''.join(chr(ord(s[0]) ^ (x // 2 % 2)) for x in range(l, r + 1)))
    print(' '.join(f'{x - l + 1}' for x in pos))