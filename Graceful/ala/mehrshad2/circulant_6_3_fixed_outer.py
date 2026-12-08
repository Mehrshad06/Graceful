"""Extend small seeds to arbitrary sizes of the opposite outer layer."""

import json
from pathlib import Path
from divisibility_T import verify

SEEDS = {
    (1, 2): [[36, 35], [0, 2, 4, 6, 8, 10], [3, 11, 16, 24, 25, 14], [1]],
    (2, 1): [[36], [2, 0, 1, 5, 3, 4], [8, 16, 28, 30, 14, 24], [31, 6]],
    (3, 2): [[48, 47], [0, 2, 4, 6, 8, 10], [12, 24, 30, 37, 21, 11], [1, 3, 5]],
    (4, 1): [[48], [3, 2, 0, 1, 4, 5], [39, 35, 31, 27, 41, 43], [44, 45, 20, 19]],
}


def construct(m, k):
    for (fixed, step), seed in SEEDS.items():
        if k == fixed and m >= step and m % step == 0:
            a,b,c,d = [list(row) for row in seed]
            q0 = 6*(step+k+3)
            a.extend(q0+6*step*i-e for i in range(1,m//step) for e in range(step))
            return [a,b,c,d]
        if m == fixed and k >= step and k % step == 0:
            a,b,c,d = construct(k,m)
            return [d,[c[-i%6] for i in range(6)],[b[-i%6] for i in range(6)],a]
    raise ValueError('Parameters outside the fixed-outer formulas')


if __name__ == '__main__':
    checks=0
    for (k,step),seed in SEEDS.items():
        verify(step,6,3,k,seed)
        for u in [1,2,3,7,23,101,1000]:
            for m1,k1 in [(step*u,k),(k,step*u)]:
                verify(m1,6,3,k1,construct(m1,k1))
                checks+=1
    output=Path(__file__).parent/'results'/'circulant_6_3_fixed_outer_validation.json'
    output.write_text(json.dumps(dict(checks=checks,failures=0),indent=2),encoding='utf-8')
    print(checks)
