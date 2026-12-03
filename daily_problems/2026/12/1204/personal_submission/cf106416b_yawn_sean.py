# Submission link: https://codeforces.com/gym/106416/submission/400708376
def main(): 
    n = II()
    nums = LII()
    
    ops = []
    seg = SegTree(fmin, inf, nums)
    
    def op(i, j):
        ops.append(f'{i + 1} {j + 1}')
        w = nums[i] + nums[j]
        nums[i] = w // 2
        nums[j] = w - w // 2
        seg.set(i, nums[i])
        seg.set(j, nums[j])
    
    for i in range(n - 1):
        while True:
            w = seg.prod(i + 1, n)
            if nums[i] <= w: break
            j = seg.max_right(i, lambda x: x > w)
            op(i, j)
    
    print(len(ops))
    if ops: print('\n'.join(map(str, ops)))