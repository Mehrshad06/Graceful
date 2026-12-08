"""Search alpha seeds with two arithmetic central layers for fixed circulants."""

from itertools import combinations, permutations
import json
from pathlib import Path
import sys


def find(n, t, k, step, g):
    q = n*(g+t+k)
    top = q-g*n
    indices = range(n)
    b = [g*i for i in indices]
    for x in range(b[-1]+1, q-g+1-step*(n-1)):
        c = [x+step*i for i in indices]
        # Sum of the CD and BC differences fixes the sum of D.
        numerator = 2*(k+t)*sum(c)-2*t*sum(b)-top*(top+1)
        if numerator % (2*n) or k != 2:
            continue
        d_total = numerator//(2*n)
        for d0 in range(x):
            d1 = d_total-d0
            if not d0 < d1 < x or d0 in b or d1 in b:
                continue
            cd = {label-d for label in c for d in (d0, d1)}
            if len(cd) != n*k or max(cd) > top:
                continue
            target = set(range(1, top+1))-cd
            # Complement of AB and CD must occur once among the nt core edges.
            by_window = {}
            for ends in combinations(c, t):
                allowed = []
                for low in b:
                    values = frozenset(end-low for end in ends)
                    if values <= target:
                        allowed.append((low, values))
                if allowed:
                    by_window[ends] = allowed
            if len(by_window) < n or set().union(*(set(row) for row in by_window)) != set(c):
                continue
            for other in permutations(c[1:]):
                order = (c[0],)+other
                options = []
                for i in indices:
                    ends = tuple(sorted(order[(i+j)%n] for j in range(t)))
                    if ends not in by_window:
                        break
                    options.append(by_window[ends])
                if len(options) != n:
                    continue
                slots = sorted(indices, key=lambda i: len(options[i]))
                assigned = [-1]*n

                def search(depth, used_b, used_diff):
                    if depth == n:
                        return True
                    i = slots[depth]
                    for low, values in options[i]:
                        if low not in used_b and not used_diff & values:
                            assigned[i] = low
                            if search(depth+1, used_b | {low}, used_diff | values):
                                return True
                    return False

                if search(0, set(), set()):
                    return [[q-e for e in range(g)], assigned, list(order), [d0, d1]]


def main():
    n = int(sys.argv[1]) if len(sys.argv)>1 else 6
    records = []
    for t in range(3, n):
        for g in (1, 2, 3, 4):
            for step in (1, 2, 3, 4):
                seed = find(n, t, 2, step, g)
                row = dict(n=n, t=t, m=g, k=2, C_step=step, layers=seed)
                records.append(row)
                if seed:
                    print(row, flush=True)
    path = Path(__file__).parent/'results'/f'circulant_ap_seeds_n{n}.json'
    path.write_text(json.dumps(records, indent=2), encoding='utf-8')
    print(len(records), 'models checked', flush=True)


if __name__ == '__main__':
    main()
