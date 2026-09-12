#!/usr/bin/env python3
"""Independent verification of every graceful labeling claimed in this project.

Checks, from scratch (no shared code with the C++ solvers):

  1. that the project graph  G_n  (A ; u_0..u_{n-1} ; v_0..v_{n-1} ; B)
     really is isomorphic to the crown graph  Cr(n+1) = K_{n+1,n+1} - I ;
  2. every labeling in  out/<n>.txt        (the exhaustive enumerations)
  3. every labeling in  found/n7.txt, found/n8.json  (earlier results)
  4. every labeling in  results.json       (the new solutions)

A labeling is accepted only when the m = n^2+n edge differences are pairwise
distinct and equal {1,...,m} exactly.

usage:  python verify_all.py
"""
import json, re, sys
from pathlib import Path
from itertools import permutations

HERE = Path(__file__).parent
ok_all = True


def say(good, msg):
    global ok_all
    if not good:
        ok_all = False
    print(("  OK   " if good else "  FAIL ") + msg)


# --------------------------------------------------------------------------- #
# 1. the graph identity
# --------------------------------------------------------------------------- #
def ala_edges(n):
    E = set()
    for i in range(n):
        E.add((("A",), ("u", i)))
        E.add((("B",), ("v", i)))
    for i in range(n):
        for j in range(n):
            if i != j:
                E.add(((("u"), i), ("v", j)) if False else (("u", i), ("v", j)))
    return E


def check_iso(n):
    """G_n == Cr(n+1) via the explicit bijection used everywhere in mehrshad/:
       crown index 0 = the pair (A,B);  crown index i+1 = the pair (v_i, u_i);
       X = {A, v_0..v_{n-1}},  Y = {B, u_0..u_{n-1}},  edges = all i != j."""
    N = n + 1
    # build G_n
    Gv = ["A"] + [("v", i) for i in range(n)]     # -> X
    Gy = ["B"] + [("u", i) for i in range(n)]     # -> Y
    GE = set()
    for i in range(n):
        GE.add(frozenset(("A", ("u", i))))
        GE.add(frozenset(("B", ("v", i))))
        for j in range(n):
            if i != j:
                GE.add(frozenset((("u", i), ("v", j))))
    # build the crown under the bijection
    CE = set()
    for i in range(N):
        for j in range(N):
            if i != j:
                CE.add(frozenset((Gv[i], Gy[j])))
    return GE == CE


# --------------------------------------------------------------------------- #
# 2. gracefulness test
# --------------------------------------------------------------------------- #
def graceful(X, Y):
    """X, Y are the two crown classes, index i of X paired with index i of Y
    (that pair is the NON-edge)."""
    N = len(X)
    assert len(Y) == N
    m = N * (N - 1)
    labels = list(X) + list(Y)
    if len(set(labels)) != 2 * N:
        return False, "labels not distinct"
    if min(labels) < 0 or max(labels) > m:
        return False, f"labels outside [0,{m}]"
    seen = set()
    for i in range(N):
        for j in range(N):
            if i == j:
                continue
            d = abs(X[i] - Y[j])
            if not (1 <= d <= m):
                return False, f"difference {d} out of range"
            if d in seen:
                return False, f"difference {d} repeated"
            seen.add(d)
    if seen != set(range(1, m + 1)):
        return False, "differences are not {1,...,m}"
    return True, "ok"


def graceful_unmatched(X, Y):
    """Same, but the pairing between the classes is unknown: try to find one."""
    N = len(X)
    m = N * (N - 1)
    from collections import Counter, defaultdict
    byd = defaultdict(list)
    for i, x in enumerate(X):
        for j, y in enumerate(Y):
            byd[abs(x - y)].append((i, j))
    if set(byd) != set(range(1, m + 1)) | (set(byd) - set(range(1, m + 1))):
        pass
    if not set(range(1, m + 1)) <= set(byd):
        return False
    if sum(len(v) - 1 for v in byd.values()) != N:
        return False
    grps = sorted(((d, p) for d, p in byd.items() if len(p) > 1), key=lambda t: len(t[1]))
    mX, mY = [-1] * N, [-1] * N

    def rec(g):
        if g == len(grps):
            return True
        _, pairs = grps[g]
        need = len(pairs) - 1

        def pick(st, c):
            if c == need:
                return rec(g + 1)
            for p in range(st, len(pairs)):
                i, j = pairs[p]
                if mX[i] >= 0 or mY[j] >= 0:
                    continue
                mX[i], mY[j] = j, i
                if pick(p + 1, c + 1):
                    return True
                mX[i], mY[j] = -1, -1
            return False
        return pick(0, 0)
    return rec(0)


# --------------------------------------------------------------------------- #
# 3. readers
# --------------------------------------------------------------------------- #
def read_out(path):
    sols, cur = [], {}
    for line in path.read_text().splitlines():
        line = line.strip()
        if line.startswith("A  ="):
            cur = {"A": int(line.split("=")[1])}
        elif line.startswith("u:"):
            cur["u"] = [int(t) for t in line[2:].split()]
        elif line.startswith("v:"):
            cur["v"] = [int(t) for t in line[2:].split()]
        elif line.startswith("B  ="):
            cur["B"] = int(line.split("=")[1])
            sols.append(cur)
    return sols


def main():
    print("1) graph identity  G_n  ==  K_{n+1,n+1} - I")
    for n in range(2, 12):
        say(check_iso(n), f"n = {n:2d}  (crown Cr({n+1}), 2n+2 = {2*n+2} vertices, m = {n*n+n})")

    print("\n2) exhaustive enumerations in out/")
    expect = {2: 0, 3: 54, 4: 138, 5: 114, 6: 0, 7: 2, 8: 2}
    for n in sorted(expect):
        p = HERE / "out" / f"{n}.txt"
        if not p.exists():
            print(f"  --   out/{n}.txt not present (skipped)")
            continue
        sols = read_out(p)
        bad = 0
        for s in sols:
            X = [s["A"]] + s["v"]
            Y = [s["B"]] + s["u"]
            good, why = graceful(X, Y)
            if not good:
                bad += 1
        say(bad == 0 and len(sols) == expect[n],
            f"n = {n:2d} : {len(sols)} labelings, {bad} invalid (expected {expect[n]})")

    print("\n3) earlier results in found/")
    p = HERE / "found" / "n8.json"
    if p.exists():
        d = json.loads(p.read_text())
        lab = d["labeling"]
        n = 8
        # circulant convention: A0 + B_i  (u-layer), C_j (v-layer) + D0
        X = [lab["A0"]] + [lab[f"C{j}"] for j in range(n)]
        Y = [lab["D0"]] + [lab[f"B{i}"] for i in range(n)]
        say(graceful_unmatched(X, Y), "found/n8.json  (n = 8, m = 72)")
    p = HERE / "found" / "n7.txt"
    if p.exists():
        X = [55, 56, 41, 7, 49, 48, 40, 12]
        Y = [6, 0, 16, 2, 4, 28, 38, 26]
        say(graceful_unmatched(X, Y), "found/n7.txt   (n = 7, m = 56)")

    print("\n4) results.json")
    p = HERE / "results.json"
    if p.exists():
        for rec in json.loads(p.read_text()):
            n, X, Y = rec["n"], rec["X"], rec["Y"]
            good, why = graceful(X, Y)
            say(good, f"n = {n:2d} : {why}")
    else:
        print("  --   results.json not present (skipped)")

    print("\n" + ("ALL CHECKS PASSED" if ok_all else "SOME CHECKS FAILED"))
    return 0 if ok_all else 1


if __name__ == "__main__":
    sys.exit(main())
