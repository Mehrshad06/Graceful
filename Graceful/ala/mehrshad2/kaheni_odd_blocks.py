"""Label r disjoint K(t,t) blocks for odd r and t dividing either outer size."""

import json
from pathlib import Path


def construct(t, r, m, k):
    if min(t, m, k) < 1 or r < 3 or r % 2 == 0 or (m % t and k % t):
        raise ValueError('Require odd r >= 3 and t dividing m or k')
    if m % t:
        a, b, c, d = construct(t, r, k, m)
        return [d, c, b, a]
    n = t*r
    h = r//2
    x = k*n+1+t*h+n*(t-1)
    a = [(k+t+t*(p+1))*n-e for p in range(m//t) for e in range(t)]
    b = [t*(r*j+(i//2 if i%2 == 0 else (i+r)//2)) for i in range(r) for j in range(t)]
    c = [x+j for j in range(n)]
    d = [x-1-n*l for l in range(k)]
    return [a, b, c, d]


def verify(t, r, m, k, layers, shifts=None):
    n = t*r
    q = n*(m+k+t)
    a, b, c, d = layers
    labels = a+b+c+d
    assert list(map(len, layers)) == [m, n, n, k]
    assert len(labels) == len(set(labels)) and min(labels) == 0 and max(labels) == q
    differences = [abs(x-y) for x in a for y in b]
    differences += [abs(x-y) for x in c for y in d]
    if shifts is None:
        shifts = [[0]*t for _ in range(t)]
    for i in range(r):
        for j in range(t):
            for rho in range(t):
                target = (i+shifts[j][rho]) % r
                differences.append(abs(b[t*i+j]-c[t*target+rho]))
    assert sorted(differences) == list(range(1, q+1))


def main():
    checks = 0
    for t in range(2, 10):
        for r in range(3, 18, 2):
            for u in [1, 2, 5]:
                for k in [1, 2, 3, 7, 11, 64]:
                    for m1, k1 in ((t*u, k), (k, t*u)):
                        verify(t, r, m1, k1, construct(t, r, m1, k1))
                        checks += 1
    shift_checks = 0
    for t, r in [(2, 3), (3, 5), (4, 9)]:
        for bitmask in range(1 << (t*t)) if t <= 3 else [1, 257, 13591, 65535]:
            shifts = [[(bitmask >> (t*j+rho)) & 1 for rho in range(t)] for j in range(t)]
            labels = construct(t, r, t, 3)
            verify(t, r, t, 3, labels, shifts)
            a, b, c, d = labels
            reverse_shifts = [[-shifts[j][rho] for j in range(t)] for rho in range(t)]
            verify(t, r, 3, t, [d, c, b, a], reverse_shifts)
            shift_checks += 2
    result = dict(checks=checks, shifted_core_checks=shift_checks, failures=0, example=dict(
        t=3, n=9, m=3, k=1, labels=construct(3, 3, 3, 1)))
    (Path(__file__).parent/'results'/'kaheni_odd_blocks_validation.json').write_text(
        json.dumps(result, indent=2), encoding='utf-8')
    print(checks, shift_checks)


if __name__ == '__main__':
    main()
