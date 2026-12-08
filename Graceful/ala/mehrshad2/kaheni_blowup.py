"""Graceful labelings for a disjoint union of complete bipartite core blocks."""

import json
from pathlib import Path


def construct(t, r, u, v):
    """Return A,B,C,D for n=tr, m=tu, k=tv and a core of r copies of K(t,t)."""
    if min(t, r, u, v) < 1 or r < 2:
        raise ValueError('Require positive parameters and r >= 2')
    if u % 2 == 0:
        seed = [[], [2*i for i in range(r)],
                [(v+1)*r+i for i in range(r)],
                [(v+1-l)*r-1 for l in range(v)]]
        seed[0] = [(v+2*p+3)*r-e for p in range(u//2) for e in range(2)]
    elif v % 2 == 0:
        a, b, c, d = construct(t, r, v, u)
        # Reversal exchanges the bipartition. Complement restores orientation.
        q = t*t*r*(u+v+1)
        return [[q-x for x in layer] for layer in (d, c, b, a)]
    elif r % 2:
        s = r//2
        seed = [[(v+j+2)*r for j in range(u)], list(range(r)),
                [v*r+s+1+i//2 if i%2 == 0 else v*r+r+(i+1)//2 for i in range(r)],
                [(j+1)*r+s for j in range(v)]]
    else:
        raise ValueError('Require odd r or even u or even v')

    a, b, c, d = seed
    assert max(b+d) < min(a+c)

    def high(layer):
        return [t*t*x-t*j for x in layer for j in range(t)]

    def low(layer):
        return [t*t*x+i for x in layer for i in range(t)]

    return [high(a), low(b), high(c), low(d)]


def verify(t, r, u, v, layers):
    a, b, c, d = layers
    q = t*t*r*(u+v+1)
    labels = a+b+c+d
    assert list(map(len, layers)) == [t*u, t*r, t*r, t*v]
    assert len(labels) == len(set(labels)) and min(labels) == 0 and max(labels) == q
    differences = [abs(x-y) for x in a for y in b]
    differences += [abs(x-y) for x in c for y in d]
    for offset in range(0, t*r, t):
        differences += [abs(x-y) for x in b[offset:offset+t] for y in c[offset:offset+t]]
    assert sorted(differences) == list(range(1, q+1))


def main():
    checks = 0
    for t in range(1, 8):
        for r in range(2, 13):
            for u in range(1, 7):
                for v in range(1, 7):
                    if r%2 or u%2 == 0 or v%2 == 0:
                        verify(t, r, u, v, construct(t, r, u, v))
                        checks += 1
    examples = []
    for t, r, u, v in [(3, 2, 2, 1), (4, 2, 1, 2), (3, 5, 1, 1)]:
        examples.append(dict(t=t, n=t*r, m=t*u, k=t*v, labels=construct(t, r, u, v)))
    result = dict(checks=checks, failures=0, examples=examples)
    (Path(__file__).parent/'results'/'kaheni_blowup_validation.json').write_text(
        json.dumps(result, indent=2), encoding='utf-8')
    print(checks)


if __name__ == '__main__':
    main()
