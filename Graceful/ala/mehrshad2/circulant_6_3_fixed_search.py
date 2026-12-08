"""Integer search for fixed-k seeds with an arithmetic B layer."""

from itertools import permutations


def find(k, g):
    n = 6
    b = tuple(g*i for i in range(n))
    m = g
    q = n*(m+k+3)
    a = [q-e for e in range(g)]
    top = q-g*n
    all_differences = (1 << top)-1

    def mask(values):
        result = 0
        for value in values:
            if not 1 <= value <= top or result & (1 << (value-1)):
                return 0
            result |= 1 << (value-1)
        return result

    from itertools import combinations
    free = tuple(i for i in range(q-g+1) if i not in b)
    for d in combinations(free, k):
        remaining = tuple(c for c in free if c not in d)
        cd = [(c,mask(abs(c-x) for x in d)) for c in remaining]
        cd = [(c,v) for c,v in cd if v]
        possible = {}
        for group in combinations(b, 3):
            candidates = []
            for c, cd_mask in cd:
                bc = mask(abs(c-x) for x in group)
                if bc and not bc & cd_mask:
                    candidates.append((c,cd_mask|bc))
            possible[group] = candidates
        for row in permutations(b[1:]):
            bo = (0,)+row
            opts = [possible[tuple(sorted(bo[(i-j)%n] for j in range(3)))] for i in range(n)]
            if any(not choices for choices in opts):
                continue
            c_order = [None]*n

            def search(slots, used_c, used_edges):
                if not slots:
                    return used_edges == all_differences
                options = [(i,[(c,v) for c,v in opts[i] if c not in used_c and not v & used_edges]) for i in slots]
                slot, choices = min(options,key=lambda item:len(item[1]))
                rest = [i for i in slots if i!=slot]
                for c, value in choices:
                    c_order[slot] = c
                    if search(rest,used_c|{c},used_edges|value):return True
                return False

            if search(list(range(n)),set(),0):
                return [a,list(bo),c_order,list(d)]


if __name__ == '__main__':
    import json
    from pathlib import Path
    import sys
    from divisibility_T import verify
    k,g = map(int,sys.argv[1:])
    layers = find(k,g)
    if layers is not None:verify(g,6,3,k,layers)
    result = dict(k=k,g=g,layers=layers)
    p = Path(__file__).parent/'results'/f'circ_6_3_fixed_k{k}_g{g}.json'
    p.write_text(json.dumps(result,indent=2),encoding='utf-8')
    print(result,flush=True)
