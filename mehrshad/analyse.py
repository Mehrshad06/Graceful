#!/usr/bin/env python3
"""Structural analysis of the enumerated graceful labelings.

Reads the `out/<n>.txt` files produced by crown_enum and reports, in the
crown picture  Cr(N) = K_{N,N} - I  (N = n+1):

  * verification of every labeling,
  * the "interleaving depth" of the two colour classes
        depth = min over a split point t of  (#Y above t) + (#X below t)
    (depth 0  <=>  the labeling is SEPARATED / alpha-like),
  * how often a class is a run of consecutive integers,
  * the distribution of gap patterns.
"""
import re, sys, collections
from pathlib import Path

HERE = Path(__file__).parent


def parse(path):
    txt = path.read_text()
    sols, cur = [], {}
    for line in txt.splitlines():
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


def to_crown(s):
    """legacy (A,u,v,B) -> crown parts X,Y with index 0 = the (A,B) pair."""
    X = [s["A"]] + s["v"]
    Y = [s["B"]] + s["u"]
    return X, Y


def verify(X, Y, m):
    N = len(X)
    labs = X + Y
    if len(set(labs)) != 2 * N or min(labs) < 0 or max(labs) > m:
        return False
    seen = set()
    for i in range(N):
        for j in range(N):
            if i == j:
                continue
            d = abs(X[i] - Y[j])
            if d in seen or not (1 <= d <= m):
                return False
            seen.add(d)
    return len(seen) == m


def depth(X, Y, m):
    """minimum number of misplaced labels over all split points, both orientations"""
    best = 10 ** 9
    for lowX in (True, False):
        lo, hi = (X, Y) if lowX else (Y, X)
        for t in range(-1, m + 1):
            bad = sum(1 for a in lo if a > t) + sum(1 for b in hi if b <= t)
            best = min(best, bad)
    return best


def runs(S):
    """length of the longest run of consecutive integers inside the set S"""
    S = sorted(S)
    best = cur = 1
    for i in range(1, len(S)):
        cur = cur + 1 if S[i] == S[i - 1] + 1 else 1
        best = max(best, cur)
    return best


def main(ns):
    for n in ns:
        p = HERE / "out" / f"{n}.txt"
        if not p.exists():
            print(f"n={n}: {p} missing"); continue
        N, m = n + 1, (n + 1) * n
        sols = parse(p)
        bad = 0
        dep = collections.Counter()
        runmax = collections.Counter()
        seps = []
        for s in sols:
            X, Y = to_crown(s)
            if not verify(X, Y, m):
                bad += 1; continue
            d = depth(X, Y, m)
            dep[d] += 1
            if d == 0:
                seps.append((sorted(X), sorted(Y)))
            runmax[max(runs(X), runs(Y))] += 1
        print(f"n = {n}  (N = {N}, m = {m}) : {len(sols)} labelings, "
              f"{bad} failed verification")
        print(f"   interleaving depth   : {dict(sorted(dep.items()))}")
        print(f"   longest consecutive run in a class : {dict(sorted(runmax.items()))}")
        if seps:
            print(f"   separated examples ({len(seps)}):")
            for X, Y in seps[:4]:
                print(f"       X={X}  Y={Y}")
        print()


if __name__ == "__main__":
    main([int(a) for a in sys.argv[1:]] or [3, 4, 5])
