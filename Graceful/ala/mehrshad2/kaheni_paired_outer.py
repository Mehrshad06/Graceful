"""Label r copies of K(t,t) when t divides one outer size and the other is even."""

import json
from pathlib import Path
from kaheni_odd_blocks import verify


def construct(t, r, m, k):
    if min(t, m, k) < 1 or r < 2:
        raise ValueError('Require positive parameters and r >= 2')
    if m % t or k % 2:
        if k % t == 0 and m % 2 == 0:
            a, b, c, d = construct(t, r, k, m)
            return [d, c, b, a]
        raise ValueError('Require t dividing one outer size and the other even')
    n = t*r
    x = k*n+1+n*(t-1)
    a = [(k+t+t*(p+1))*n-e for p in range(m//t) for e in range(t)]
    b = [t*(r*j+i) for i in range(r) for j in range(t)]
    c = [x+2*t*i+rho for i in range(r) for rho in range(t)]
    d = [x-1-t*e-2*n*l for l in range(k//2) for e in range(2)]
    return [a, b, c, d]


def main():
    checks = 0
    for t in range(1, 10):
        for r in range(2, 15):
            for u in (1, 2, 5):
                for k in (2, 4, 6, 8, 24):
                    for m1, k1 in ((t*u, k), (k, t*u)):
                        verify(t, r, m1, k1, construct(t, r, m1, k1))
                        checks += 1
    example = dict(t=4, r=2, m=4, k=2, labels=construct(4, 2, 4, 2))
    output = Path(__file__).parent/'results'/'kaheni_paired_outer_validation.json'
    output.write_text(json.dumps(dict(checks=checks, failures=0, example=example), indent=2), encoding='utf-8')
    print(checks)


if __name__ == '__main__':
    main()
