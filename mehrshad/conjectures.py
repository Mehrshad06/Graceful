#!/usr/bin/env python3
"""Test a large battery of candidate conjectures against EVERY graceful labeling
we know (n = 3,4,5 complete; n = 7,8 complete but only 2 each), and report the
percentage of solutions satisfying each one.

Two columns are reported, because Aut(G_n) = S_{n+1} x Z_2 MOVES the apex pair:

  CANON  : holds for the canonical representative  A=0, u_0=m, v_1<...<v_{n-1}
  EXISTS : holds for at least one of the 2(n+1) role assignments of the orbit

A rule is only usable as a *sound* pruning rule if it is 100% AND proved.
Anything else is a heuristic: pruning with it makes the search incomplete
(it can still find solutions faster, but can no longer prove non-existence).

Rules marked [TRIVIAL] are automatic consequences of the canonical form
(A = 0 and u_0 = m) and carry no information.

usage:  python conjectures.py [n ...]
"""
import sys
from pathlib import Path
from collections import Counter

HERE = Path(__file__).parent


def read_out(n):
    p = HERE / "out" / f"{n}.txt"
    sols, cur = [], {}
    for line in p.read_text().splitlines():
        line = line.strip()
        if line.startswith("A  ="):
            cur = {"A": int(line.split("=")[1])}
        elif line.startswith("u:"):
            cur["u"] = [int(t) for t in line[2:].split()]
        elif line.startswith("v:"):
            cur["v"] = [int(t) for t in line[2:].split()]
        elif line.startswith("B  ="):
            cur["B"] = int(line.split("=")[1])
            sols.append(([cur["A"]] + cur["v"], [cur["B"]] + cur["u"]))
    return sols


def roles(X, Y):
    """the 2N role assignments (A,B,u,v) of the Aut-orbit"""
    N = len(X)
    for k in range(N):
        for P, Q in ((X, Y), (Y, X)):
            yield (P[k], Q[k],
                   [Q[i] for i in range(N) if i != k],     # u  (B's row)
                   [P[i] for i in range(N) if i != k])     # v  (A's row)


def canon_role(X, Y):
    N = len(X)
    for k in range(N):
        if X[k] == 0:
            return (X[k], Y[k], [Y[i] for i in range(N) if i != k],
                    [X[i] for i in range(N) if i != k])
    for k in range(N):
        if Y[k] == 0:
            return (Y[k], X[k], [X[i] for i in range(N) if i != k],
                    [Y[i] for i in range(N) if i != k])


def depth(X, Y, m):
    """minimum number of misplaced labels over all thresholds and orientations"""
    best = 10 ** 9
    for lowFirst in (True, False):
        lo, hi = (X, Y) if lowFirst else (Y, X)
        for t in range(-1, m + 1):
            best = min(best, sum(1 for a in lo if a > t) + sum(1 for b in hi if b <= t))
    return best


# --------------------------------------------------------------------------- #
#  the battery.   each entry: name -> f(A,B,u,v,m,n)
# --------------------------------------------------------------------------- #
def battery():
    P = {}
    # ---------- the user's conjectures --------------------------------------
    P["U1  sum(u) > B                    [TRIVIAL]"] = lambda A,B,u,v,m,n: sum(u) > B
    P["U2  sum(u) > B + sum(v)"]                     = lambda A,B,u,v,m,n: sum(u) > B + sum(v)
    P["U3  min(u) > min(v)"]                         = lambda A,B,u,v,m,n: min(u) > min(v)
    # ---------- companions of the same shape --------------------------------
    P["C1  sum(u) > sum(v)"]                         = lambda A,B,u,v,m,n: sum(u) > sum(v)
    P["C2  sum(u) > 2*sum(v)"]                       = lambda A,B,u,v,m,n: sum(u) > 2*sum(v)
    P["C3  max(u) > max(v)               [TRIVIAL]"] = lambda A,B,u,v,m,n: max(u) > max(v)
    P["C4  min(u) > max(v)  (separated)"]            = lambda A,B,u,v,m,n: min(u) > max(v)
    P["C5  B > A                         [TRIVIAL]"] = lambda A,B,u,v,m,n: B > A
    P["C6  B > m/2"]                                 = lambda A,B,u,v,m,n: 2*B > m
    P["C7  B < m/2"]                                 = lambda A,B,u,v,m,n: 2*B < m
    P["C8  sum(u)+sum(v)+A+B > n*m/2"]               = lambda A,B,u,v,m,n: 2*(sum(u)+sum(v)+A+B) > (n+1)*m
    # ---------- extremes / spread -------------------------------------------
    P["E1  max(u)-min(u) > max(v)-min(v)"]           = lambda A,B,u,v,m,n: max(u)-min(u) > max(v)-min(v)
    P["E2  min(u) <= n"]                             = lambda A,B,u,v,m,n: min(u) <= n
    P["E3  min(v) <= n"]                             = lambda A,B,u,v,m,n: min(v) <= n
    P["E4  max(u) >= m-n"]                           = lambda A,B,u,v,m,n: max(u) >= m-n
    P["E5  max(v) >= m-n"]                           = lambda A,B,u,v,m,n: max(v) >= m-n
    # ---------- parity ------------------------------------------------------
    P["P1  #even(u row) >= #even(v row)"]            = lambda A,B,u,v,m,n: sum(1 for z in u if z%2==0) >= sum(1 for z in v if z%2==0)
    P["P2  one class entirely even"]                 = lambda A,B,u,v,m,n: all(z%2==0 for z in u+[B]) or all(z%2==0 for z in v+[A])
    P["P3  A, B opposite parity"]                    = lambda A,B,u,v,m,n: (A+B)%2 == 1
    return P


def crown_props(X, Y, m, n):
    """Aut-invariant properties of the whole labeling"""
    N = n + 1
    lab = sorted(X + Y)
    d = depth(X, Y, m)
    mid = sum(1 for z in lab if m/4 < z < 3*m/4)
    return {
        "I1  interleaving depth <= 1": d <= 1,
        "I2  interleaving depth <= 2": d <= 2,
        "I3  <= half the labels in the middle half": mid <= N,
        "I4  some class has a run of N-1 consecutive": has_run(X, N-1) or has_run(Y, N-1),
        "I5  labels 0,1 both used": 0 in lab and 1 in lab,
        "I6  labels m,m-1 both used": m in lab and m-1 in lab,
        "I7  at least 3 labels in [0,n]": sum(1 for z in lab if z <= n) >= 3,
        "I8  at least 3 labels in [m-n,m]": sum(1 for z in lab if z >= m-n) >= 3,
    }


def has_run(S, k):
    S = sorted(S)
    best = cur = 1
    for i in range(1, len(S)):
        cur = cur + 1 if S[i] == S[i-1] + 1 else 1
        best = max(best, cur)
    return best >= k


def main(ns):
    for n in ns:
        p = HERE / "out" / f"{n}.txt"
        if not p.exists():
            continue
        sols = read_out(n)
        if not sols:
            print(f"\n########## n = {n} : no graceful labelings ##########")
            continue
        m = n * (n + 1)
        print(f"\n########## n = {n}   (N = {n+1}, m = {m})   {len(sols)} labelings ##########")
        print(f"{'conjecture':<44}{'CANON':>18}{'EXISTS':>18}")
        print("-" * 80)
        B = battery()
        for name, f in B.items():
            c = sum(1 for X, Y in sols if f(*canon_role(X, Y), m, n))
            e = sum(1 for X, Y in sols if any(f(*r, m, n) for r in roles(X, Y)))
            t = len(sols)
            print(f"{name:<44}{c:>6}/{t:<4}{100*c/t:6.2f}% {e:>6}/{t:<4}{100*e/t:6.2f}%")
        print("-" * 80)
        print(f"{'Aut-INVARIANT property (no role choice)':<44}{'HOLDS':>18}")
        agg = Counter()
        for X, Y in sols:
            for k, val in crown_props(X, Y, m, n).items():
                if val:
                    agg[k] += 1
        for k in sorted(crown_props(*sols[0], m, n)):
            print(f"{k:<44}{agg[k]:>6}/{len(sols):<4}{100*agg[k]/len(sols):6.2f}%")


if __name__ == "__main__":
    main([int(a) for a in sys.argv[1:]] or [3, 4, 5, 7, 8])
