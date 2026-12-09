# Submission link: https://codeforces.com/gym/106881/submission/401274945
def main(): 
    n = II()
    pts = [tuple(MII()) for _ in range(n)]
    
    if n == 1:
        print(math.pi * math.hypot(pts[0][0], pts[0][1]))
    else:
        k = n // 2
        ans = 0
        
        for i in range(n):
            x1, y1 = pts[i]
            angles = []
            for j in range(n):
                if i != j:
                    x2, y2 = pts[j]
                    angles.append(math.atan2(y2 - y1, x2 - x1))
            
            angles.sort()
            for j in range(k + 1):
                angles.append(angles[j] + math.pi * 2)
            
            total = 0
            for j in range(n - 1):
                l1, r1 = angles[j] + math.pi, angles[j + 1] + math.pi
                l2, r2 = angles[j + k], angles[j + 1 + k]
                total += fmax(0, fmin(r1, r2) - fmax(l1, l2))
            
            ans += total * math.hypot(x1, y1)
        
        print(ans / 2)