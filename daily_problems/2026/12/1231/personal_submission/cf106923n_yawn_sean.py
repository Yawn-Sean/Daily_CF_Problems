# Submission link: https://codeforces.com/gym/106923/submission/404114436
def main(): 
    t = II()
    outs = []
    
    for _ in range(t):
        n = II()
        nums = LII()
        
        if n == 3:
            if min(nums) == max(nums):
                outs.append('1')
                outs.append('1 2 3')
            else:
                outs.append('-1')
        else:
            ops = []
            def op(x):
                ops.append(f'{x} {x + 1} {x + 2}')
                ops.append(f'{x} {x + 1} {x + 3}')
                ops.append(f'{x} {x + 2} {x + 3}')
                ops.append(f'{x + 1} {x + 2} {x + 3}')
            
            for i in range(n // 4):
                op(i * 4 + 1)
            op(n - 3)
            
            outs.append(f'{len(ops)}')
            outs.append('\n'.join(ops))
    
    print('\n'.join(outs))