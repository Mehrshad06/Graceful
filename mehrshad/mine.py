#!/usr/bin/env python3
"""Pattern mining over the complete solution sets in out/*.txt.

Every candidate property is reported twice:

  CANON  -- fraction of solutions whose canonical representative
            (A=0, u_0=m, v_1<...<v_{n-1}) has the property;
  EXISTS -- fraction of solutions for which SOME representative of the
            Aut-orbit has it.

That distinction matters because Aut(G_n) = S_{n+1} x Z_2 moves the apex pair
(A,B): any of the N = n+1 matched index pairs may play the role of (A,B), and
the two classes may be swapped.  So a role assignment is one of 2N choices, and
row-internal order is irrelevant for sums/min/max.

Only a property with CANON = 100% (or EXISTS = 100%) is a candidate theorem;
anything below that is at best a heuristic and must NOT be used as a sound
pruning rule.

usage:  python mine.py [n ...]        (default 3 4 5 7 8)
"""
import sys
from pathlib import Path
from collections import Counter, defaultdict
from itertools import combinations

HERE = Path(__file__).parent


# --------------------------------------------------------------------------- #
def read_out(n):
    """returns list of (X, Y) crown classes; index i of X is matched to index i of Y"""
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
    """all 2N role assignments (A,B,u,v) of one Aut-orbit.
    Choosing crown index k as the apex pair and optionally swapping classes."""
    N = len(X)
    out = []
    for k in range(N):
        for swap in (False, True):
            P, Q = (X, Y) if not swap else (Y, X)
            A, B = P[k], Q[k]
            v = [P[i] for i in range(N) if i != k]      # v sits with A's class
            u = [Q[i] for i in range(N) if i != k]      # u sits with B's class
            out.append((A, B, u, v))
    return out


def canon_role(X, Y):
    """the canonical representative: A = 0 (in X), B its partner."""
    N = len(X)
    for k in range(N):
        if X[k] == 0:
            return (X[k], Y[k], [Y[i] for i in range(N) if i != k],
                    [X[i] for i in range(N) if i != k])
    for k in range(N):
        if Y[k] == 0:
            return (Y[k], X[k], [X[i] for i in range(N) if i != k],
                    [Y[i] for i in range(N) if i != k])
    raise AssertionError


# --------------------------------------------------------------------------- #
# candidate properties, each a predicate on one role assignment (A,B,u,v)
# --------------------------------------------------------------------------- #
PROPS = {
    # ---- the user's three conjectures (d = B, the bottom apex) --------------
    "USER-1  sum(u) > B":            lambda A, B, u, v: sum(u) > B,
    "USER-2  sum(u) > B + sum(v)":   lambda A, B, u, v: sum(u) > B + sum(v),
    "USER-3  min(u) > min(v)":       lambda A, B, u, v: min(u) > min(v),
    # ---- natural companions ------------------------------------------------
    "sum(u) > sum(v)":               lambda A, B, u, v: sum(u) > sum(v),
    "max(u) > max(v)":               lambda A, B, u, v: max(u) > max(v),
    "A < B":                         lambda A, B, u, v: A < B,
    "A + B < sum(u)":                lambda A, B, u, v: A + B < sum(u),
    "B between min(u),max(u)":       lambda A, B, u, v: min(u) < B < max(u),
    "A between min(v),max(v)":       lambda A, B, u, v: min(v) < A < max(v),
    "sum(u)+sum(v)+A+B odd":         lambda A, B, u, v: (sum(u) + sum(v) + A + B) % 2 == 1,
}


def prop_stats(sols, n):
    N = n + 1
    res = {}
    for name, f in PROPS.items():
        c_ok = e_ok = 0
        for X, Y in sols:
            A, B, u, v = canon_role(X, Y)
            if f(A, B, u, v):
                c_ok += 1
            if any(f(*r) for r in roles(X, Y)):
                e_ok += 1
        res[name] = (c_ok, e_ok, len(sols))
    return res


# --------------------------------------------------------------------------- #
# global (Aut-invariant) structural statistics
# --------------------------------------------------------------------------- #
def invariants(sols, n):
    N, m = n + 1, (n + 1) * n
    out = {}

    # exact sum identity   m(m+1)/2 = (N-1)(SX - SY) + 2*S_inv
    idok = 0
    for X, Y in sols:
        S = sum(max(0, y - x) for x in X for y in Y) - sum(max(0, y - x)
                                                           for x, y in zip(X, Y))
        lhs = m * (m + 1) // 2
        if lhs == (N - 1) * (sum(X) - sum(Y)) + 2 * S:
            idok += 1
    out["sum identity holds"] = (idok, len(sols))

    # parity split
    par = Counter()
    for X, Y in sols:
        par[(sum(1 for z in X if z % 2 == 0), sum(1 for z in Y if z % 2 == 0))] += 1
    out["#even labels per class"] = par

    # total label sum parity  (Rosa's residual constraint)
    out["total label sum parity"] = Counter((sum(X) + sum(Y)) % 2 for X, Y in sols)

    # how tight is the L_K * H_K >= K bound?
    slack = Counter()
    for X, Y in sols:
        lab = sorted(X + Y)
        worst = 10 ** 9
        for K in range(1, m + 1):
            L = sum(1 for z in lab if z < K)
            H = sum(1 for z in lab if z > m - K)
            worst = min(worst, L * H - K)
        slack[worst] += 1
    out["min slack of L_K*H_K - K"] = slack

    # labels never used
    used = Counter()
    for X, Y in sols:
        for z in X + Y:
            used[z] += 1
    never = [z for z in range(m + 1) if used[z] == 0]
    out["labels never used"] = never
    out["label freq (first/last 6)"] = ([used[z] for z in range(min(6, m + 1))],
                                        [used[z] for z in range(max(0, m - 5), m + 1)])
    return out


def main(ns):
    for n in ns:
        p = HERE / "out" / f"{n}.txt"
        if not p.exists():
            continue
        sols = read_out(n)
        if not sols:
            print(f"\n===== n = {n}: no solutions =====")
            continue
        N, m = n + 1, n * (n + 1)
        print(f"\n===== n = {n}  (N = {N}, m = {m}) : {len(sols)} labelings =====")
        print(f"{'property':<32} {'CANON':>16} {'EXISTS':>16}")
        for name, (c, e, t) in prop_stats(sols, n).items():
            print(f"{name:<32} {c:>5}/{t:<4} {100*c/t:6.2f}% "
                  f"{e:>5}/{t:<4} {100*e/t:6.2f}%")
        inv = invariants(sols, n)
        print("  --- Aut-invariant statistics ---")
        print(f"  exact sum identity        : {inv['sum identity holds'][0]}/{inv['sum identity holds'][1]}")
        print(f"  total label sum parity    : {dict(inv['total label sum parity'])}")
        print(f"  min slack L_K*H_K - K     : {dict(sorted(inv['min slack of L_K*H_K - K'].items()))}")
        nu = inv["labels never used"]
        print(f"  labels never used ({len(nu)})   : {nu[:20]}{' ...' if len(nu) > 20 else ''}")
        ev = inv["#even labels per class"]
        print(f"  (#even in X, #even in Y)  : {dict(sorted(ev.items()))}")


if __name__ == "__main__":
    main([int(a) for a in sys.argv[1:]] or [3, 4, 5, 7, 8])
