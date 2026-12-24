# Submission link: https://codeforces.com/gym/105712/submission/403402826
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n, m = MII()
        grid = [LII() for _ in range(n)]
        
        dirs = [(-1, 0), (0, 1), (1, 0), (0, -1)]
        
        def op(x, y):
            if 0 <= x < n and 0 <= y < m:
                grid[x][y] -= 1
                if (x + y) % 2: grid[x][y] %= 5
                else: grid[x][y] %= 3
        
        ops = []
        
        def press(x, y):
            ops.append(f'{x + 1} {y + 1}')
            op(x, y)
            for dx, dy in dirs:
                op(x + dx, y + dy)
        
        for i in range(n):
            for j in range(m):
                if (i + j) % 2:
                    for w in range(5):
                        if (grid[i][j] - w * 3) % 5 == 0:
                            for _ in range(w * 3):
                                press(i, j)
                            break
                else:
                    for w in range(3):
                        if (grid[i][j] - w * 5) % 3 == 0:
                            for _ in range(w * 5):
                                press(i, j)
                            break
        
        outs.append(f'{len(ops)}')
        outs.append('\n'.join(ops))
    
    print('\n'.join(outs))