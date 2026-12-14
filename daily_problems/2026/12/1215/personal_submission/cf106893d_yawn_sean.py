# Submission link: https://codeforces.com/gym/106893/submission/402053099
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n = II()
        nums = LII()
        
        vis = [-1] * (2 * n + 1)
        
        for i in range(n):
            vis[nums[i] + n] = i
        
        if vis[n] >= 0:
            outs.append(f'{1} {vis[n] + 1}')
            continue
        
        x, y = -1, -1
        for i in range(1, n + 1):
            if vis[n - i] >= 0 and vis[n + i] >= 0:
                x, y = vis[n - i], vis[n + i]
        
        if x != -1:
            outs.append(f'2 {x + 1} {y + 1}')
            continue
        
        vals = [0] * (n + 1)
        pos = [0] * (n + 1)
        
        for i in range(n):
            vals[abs(nums[i])] = nums[i]
            pos[abs(nums[i])] = i
        
        if vals[1] < 0:
            for i in range(n + 1):
                vals[i] = -vals[i]
        
        chosen = []
        for i in range(3, n + 1):
            if vals[i] + vals[i - 1] + vals[1] == 0:
                chosen = [pos[1], pos[i - 1], pos[i]]
                break
        
        if chosen:
            outs.append(f'3 {" ".join(str(x + 1) for x in chosen)}')
            continue
        
        l = -1
        for i in range(2, n + 1):
            if vals[i] < 0:
                l = i
                break
        
        r = -1
        for i in range(n - 1, 1, -1):
            if vals[i] < 0 and vals[i + 1] > 0:
                r = i
                break
        
        if l != -1 and r != -1 and l < r:
            outs.append(f'4 {pos[l - 1] + 1} {pos[l] + 1} {pos[r] + 1} {pos[r + 1] + 1}')
        else:
            outs.append('-1')
    
    print('\n'.join(outs))