# Submission link: https://codeforces.com/gym/106855/submission/401169543
def main(): 
    n = II()
    x, y = 0, 0
    
    vecs = [[] for _ in range(n)]
    
    for i in range(n):
        x1, y1, x2, y2, x3, y3 = MII()
        
        pts = [(x1, y1), (x2, y2), (x3, y3)]
        
        dx1, dy1 = x2 - x1, y2 - y1
        dx2, dy2 = x3 - x2, y3 - y2
        
        if dx1 * dy2 < dx2 * dy1:
            pts[1], pts[2] = pts[2], pts[1]
        
        idx = pts.index(min(pts))
        pts = pts[idx:] + pts[:idx]
        
        x1, y1 = pts[0]
        x2, y2 = pts[1]
        x3, y3 = pts[2]
        
        x += x1
        y += y1
        
        vecs[i].append((x2 - x1, y2 - y1))
        vecs[i].append((x3 - x2, y3 - y2))
        vecs[i].append((x1 - x3, y1 - y3))
    
    def merge_dir(v1, v2):
        ans = []
        pt1 = pt2 = 0
        
        while pt1 < len(v1) and pt2 < len(v2):
            x1, y1 = v1[pt1]
            x2, y2 = v2[pt2]
            
            if x1 * y2 > x2 * y1:
                ans.append(v1[pt1])
                pt1 += 1
            else:
                ans.append(v2[pt2])
                pt2 += 1
        
        while pt1 < len(v1):
            ans.append(v1[pt1])
            pt1 += 1
        
        while pt2 < len(v2):
            ans.append(v2[pt2])
            pt2 += 1
        
        return ans
    
    def merge(vec1, vec2):
        pos1 = []
        neg1 = []
        
        pos2 = []
        neg2 = []
        
        for x, y in vec1:
            if x > 0 or (x == 0 and y > 0): pos1.append((x, y))
            else: neg1.append((x, y))
        
        for x, y in vec2:
            if x > 0 or (x == 0 and y > 0): pos2.append((x, y))
            else: neg2.append((x, y))
        
        return merge_dir(pos1, pos2) + merge_dir(neg1, neg2)
    
    while len(vecs) > 1:
        nvecs = []
        
        for i in range(0, len(vecs), 2):
            if i + 1 == len(vecs): nvecs.append(vecs[i])
            else: nvecs.append(merge(vecs[i], vecs[i + 1]))
        
        vecs = nvecs
    
    ans = x * x + y * y
    
    for dx, dy in vecs[0]:
        x += dx
        y += dy
        ans = fmax(ans, x * x + y * y)
    
    print(ans)