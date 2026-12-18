from itertools import product
from functools import lru_cache
from collections import deque

def diff(items):
    counts = [0, 0, 0]
    for a in items:
        counts[a] += 1
    return counts[0]-counts[2], counts[1]-counts[2]

def width(x, y):
    return max(x, y, 0) - min(x, y, 0)

@lru_cache(None)
def shifts(s):
    a,b,c,d = s
    return ((a,b,c+1,d), (-b,a-b,d-c,1-c), (b-a,-a,-d-1,c-d-1))

@lru_cache(None)
def combine(u, v, limit):
    return raw_join([u], [v], limit)

def join(left, right, limit):
    return frozenset().union(*(combine(u,v,limit) for u in left for v in right))

def raw_join(left, right, limit):
    out = set()
    for a,b,c,d in left:
        for state in right:
            for x,y,z,w in shifts(state):
                if width(a+x,b+y)<=limit and width(c+z,d+w)<=limit:
                    out.add((a+x,b+y,c+z,d+w))
    return frozenset(out)

def close(base, limit):
    queue = deque(base)
    known = set()
    while queue:
        s = queue.popleft()
        if any(t<=s for t in known):
            continue
        if not any(width(a,b)<=1 and width(c,d)<=1 for a,b,c,d in s):
            print('failed',len(known),len(s))
            return False
        known = {t for t in known if not s<t}
        known.add(s)
        for t in known:
            queue.append(join(s,t,limit))
            if s!=t:
                queue.append(join(t,s,limit))
    print('passed',len(known),sum(map(len,known)))
    return known



