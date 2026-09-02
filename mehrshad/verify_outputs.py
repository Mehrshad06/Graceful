#!/usr/bin/env python3
# verify_outputs.py  —  author: mehrshad
# Independently re-verifies every labeling in output/<n>.txt:
#   - labels distinct and in [0, m]
#   - the m edge differences are exactly {1, ..., m}
# Usage:  python verify_outputs.py            (checks output/3,4,5.txt)
#         python verify_outputs.py 3 4 5 7
import sys, re, os

def edges(n):
    A, B = 'A', 'B'
    u = [('u', i) for i in range(n)]
    v = [('v', j) for j in range(n)]
    E = []
    for i in range(n): E.append((A, u[i]))
    for j in range(n): E.append((B, v[j]))
    for i in range(n):
        for j in range(n):
            if i != j: E.append((u[i], v[j]))
    return E

def check_block(n, A, U, V, B):
    m = n*n + n
    lab = {'A': A, 'B': B}
    for i in range(n): lab[('u', i)] = U[i]
    for j in range(n): lab[('v', j)] = V[j]
    vals = list(lab.values())
    if len(set(vals)) != len(vals): return "duplicate label"
    if any(x < 0 or x > m for x in vals): return "label out of [0,m]"
    diffs = [abs(lab[a] - lab[b]) for (a, b) in edges(n)]
    if len(diffs) != m: return f"edge count {len(diffs)} != {m}"
    if sorted(diffs) != list(range(1, m+1)): return "differences != {1..m}"
    return None

def parse(path, n):
    txt = open(path, encoding='utf-8', errors='replace').read()
    blocks = re.split(r'-+ answer \d+ -+', txt)[1:]
    ok = 0
    for b in blocks:
        nums = re.findall(r'-?\d+', b.replace('A  =', 'A=').replace('B  =', 'B='))
        # expected: A(1) u(n) v(n) B(1)
        mA = re.search(r'A\s*=\s*(-?\d+)', b); mB = re.search(r'B\s*=\s*(-?\d+)', b)
        mU = re.search(r'u:\s*([-\d ]+)', b);  mV = re.search(r'v:\s*([-\d ]+)', b)
        if not (mA and mB and mU and mV): return None, "parse error"
        A = int(mA.group(1)); B = int(mB.group(1))
        U = [int(x) for x in mU.group(1).split()][:n]
        V = [int(x) for x in mV.group(1).split()][:n]
        err = check_block(n, A, U, V, B)
        if err: return None, f"BAD labeling: {err}\n{b.strip()}"
        ok += 1
    return ok, None

if __name__ == '__main__':
    ns = [int(x) for x in sys.argv[1:]] or [3, 4, 5]
    allgood = True
    for n in ns:
        p = os.path.join('output', f'{n}.txt')
        if not os.path.exists(p):
            print(f'n={n}: {p} not found'); allgood = False; continue
        cnt, err = parse(p, n)
        if err: print(f'n={n}: FAIL — {err}'); allgood = False
        else:   print(f'n={n}: all {cnt} labelings verified graceful  [OK]')
    sys.exit(0 if allgood else 1)
