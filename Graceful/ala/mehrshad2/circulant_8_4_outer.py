"""Circ_8(4): either outer size divisible by four, the other arbitrary."""

import json
from pathlib import Path
from divisibility_T import verify


def construct(m,k):
    if min(m,k)<1:raise ValueError('Require positive outer sizes')
    if m%4:
        if k%4:raise ValueError('An outer size must be divisible by 4')
        a,b,c,d=construct(k,m)
        return [d,[c[-i%8] for i in range(8)],[b[-i%8] for i in range(8)],a]
    a=[8*(k+8+4*p)-e for p in range(m//4) for e in range(4)]
    b=[0,12,28,8,24,4,20,16]
    c=[8*k+27+i for i in [0,1,4,5,2,3,6,7]]
    d=[34+8*i for i in range(k)]
    return [a,b,c,d]


if __name__=='__main__':
    count=0
    for u in [1,2,4,11,101]:
        for v in [1,2,3,5,12,43,117,1000]:
            for m,k in [(4*u,v),(v,4*u)]:
                verify(m,8,4,k,construct(m,k))
                count+=1
    output=Path(__file__).parent/'results'/'circulant_8_4_outer_validation.json'
    output.write_text(json.dumps(dict(checks=count,failures=0,example=construct(4,1)),indent=2),encoding='utf-8')
    print(count)
