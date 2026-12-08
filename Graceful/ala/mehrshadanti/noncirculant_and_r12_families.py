"""Non-circulant connected families via twisted odd covers, K_{a,a} blowups,
exact 3-edge core trades on Circ_12(3), and the Circ_{12t}(t) (r = 12) family.
"""

from __future__ import annotations

import json
import sys
from pathlib import Path

from circulant_even_families import (
    T3_G2_GC3_BETAS,
    beta_from_rows,
    beta_r2_even_t,
    beta_r4_even_t,
    beta_r6_even_t,
    beta_r8_even_t,
    beta_t2_even_r,
    check_core_pair,
    lift_core_pair_1_t,
    lift_core_pair_2_3_t3,
)


def circulant_edges(n: int, t: int) -> list[tuple[int, int]]:
    return [(i, (i + s) % n) for i in range(n) for s in range(t)]


def verify_general_bipartite_ala(
    m: int,
    n: int,
    t: int,
    k: int,
    A: list[int],
    B: list[int],
    C: list[int],
    D: list[int],
    edges: list[tuple[int, int]],
    require_connected: bool = True,
) -> tuple[bool, str]:
    """Independent from-scratch verifier for Ala(m, G, k) with arbitrary t-regular bipartite G."""
    if min(m, n, t, k) < 1:
        return False, "invalid parameters"
    if len(A) != m or len(B) != n or len(C) != n or len(D) != k:
        return False, "layer size mismatch"
    q = n * (m + t + k)
    labels = A + B + C + D
    if len(set(labels)) != len(labels):
        return False, "duplicate vertex label"
    if any(not isinstance(x, int) or x < 0 or x > q for x in labels):
        return False, "label out of [0, q]"
    if len(set(edges)) != t * n:
        return False, "core edge count / uniqueness failure"
    adj = [set() for _ in range(2 * n)]
    for i, j in edges:
        if not (0 <= i < n and 0 <= j < n):
            return False, "edge vertex index out of range"
        adj[i].add(n + j)
        adj[n + j].add(i)
    if any(len(row) != t for row in adj):
        return False, "core not t-regular"
    if require_connected:
        seen = {0}
        stack = [0]
        while stack:
            v = stack.pop()
            for w in adj[v] - seen:
                seen.add(w)
                stack.append(w)
        if len(seen) != 2 * n:
            return False, "core not connected"
    diffs = (
        [abs(a - b) for a in A for b in B]
        + [abs(B[i] - C[j]) for i, j in edges]
        + [abs(c - d) for c in C for d in D]
    )
    if len(diffs) != q or sorted(diffs) != list(range(1, q + 1)):
        return False, "edge differences != {1..q}"
    return True, "ok"


def twisted_odd_cover(
    A: list[int],
    B: list[int],
    C: list[int],
    D: list[int],
    edges: list[tuple[int, int]],
    s: int,
    twist_edge: tuple[int, int] | None = None,
) -> tuple[list[int], list[int], list[int], list[int], list[tuple[int, int]]]:
    """Lift a strictly layered (B < D < C < A or C < A < B < D) core labeling to a connected s-fold cover (odd s >= 1)."""
    if s < 1 or s % 2 == 0:
        raise ValueError("Require odd positive cover degree s")
    if twist_edge is None:
        twist_edge = edges[0]
    assert twist_edge in set(edges)
    h = s // 2
    psi = [v // 2 if v % 2 == 0 else (v + s) // 2 for v in range(s)]
    if max(B) < min(D) and max(D) < min(C) and max(C) < min(A):
        A2 = [s * x for x in A]
        B2 = [s * b + psi[v] for b in B for v in range(s)]
        C2 = [s * c + w - h for c in C for w in range(s)]
        D2 = [s * d + h for d in D]
        twist_shift = 1
    elif max(C) < min(A) and max(A) < min(B) and max(B) < min(D):
        A2 = [s * a + h for a in A]
        B2 = [s * b + v - h for b in B for v in range(s)]
        C2 = [s * c + psi[w] for c in C for w in range(s)]
        D2 = [s * d for d in D]
        twist_shift = -1
    else:
        raise AssertionError("Require strict B < D < C < A or C < A < B < D layer ordering")
    E2 = [
        (i * s + v, j * s + ((v + twist_shift * int((i, j) == twist_edge)) % s))
        for i, j in edges
        for v in range(s)
    ]
    return A2, B2, C2, D2, E2


def kaa_blowup(
    A: list[int],
    B: list[int],
    C: list[int],
    D: list[int],
    edges: list[tuple[int, int]],
    a: int,
) -> tuple[list[int], list[int], list[int], list[int], list[tuple[int, int]]]:
    """Apply K_{a,a}-blowup to any consistent bipartite layered labeling (B < D < C < A or C < A < B < D)."""
    if a < 1:
        raise ValueError("Require positive blowup factor a")
    a2 = a * a
    if max(B) < min(D) and max(D) < min(C) and max(C) < min(A):
        A2 = [a2 * x - r for x in A for r in range(a)]
        B2 = [a2 * y + a * q0 for y in B for q0 in range(a)]
        C2 = [a2 * x - r for x in C for r in range(a)]
        D2 = [a2 * y + a * q0 for y in D for q0 in range(a)]
    elif max(C) < min(A) and max(A) < min(B) and max(B) < min(D):
        A2 = [a2 * y + a * q0 for y in A for q0 in range(a)]
        B2 = [a2 * x - r for x in B for r in range(a)]
        C2 = [a2 * y + a * q0 for y in C for q0 in range(a)]
        D2 = [a2 * x - r for x in D for r in range(a)]
    else:
        raise AssertionError("Require strict B < D < C < A or C < A < B < D layer ordering")
    E2 = [(i * a + q0, j * a + r) for i, j in edges for q0 in range(a) for r in range(a)]
    return A2, B2, C2, D2, E2


def beta_r12_even_t(h: int) -> list[int]:
    """Core-pair (1, 2h) on Circ_{24h}(2h) (t=2h even, r=12) for h in {1,2,3,4} and ALL h >= 6."""
    if h == 5:
        raise ValueError("t=10 (h=5) at r=12 is currently open")
    if h == 1:
        return beta_t2_even_r(6)
    if h == 2:
        rows = [
            (0, 0, (0, 1, 2, 3, 6, 4, 10, 5, 9, 7, 8, 11)),
            (1, 2, (0, 2, 3, 9, 6, 4, 1, 10, 7, 8, 5, 11)),
        ]
    elif h == 3:
        rows = [
            (0, 0, (0, 1, 2, 3, 4, 5, 10, 7, 6, 9, 8, 11)),
            (1, 2, (0, 2, 1, 3, 9, 4, 10, 5, 7, 6, 11, 8)),
            (2, 4, (0, 2, 8, 5, 3, 4, 10, 9, 6, 1, 7, 11)),
        ]
    elif h == 4:
        rows = [
            (0, 0, (0, 1, 2, 3, 4, 5, 11, 7, 10, 8, 6, 9)),
            (1, 2, (0, 1, 2, 4, 10, 5, 3, 9, 8, 7, 6, 11)),
            (2, 4, (0, 1, 3, 9, 2, 4, 10, 5, 8, 7, 6, 11)),
            (3, 6, (0, 2, 1, 5, 3, 4, 10, 8, 7, 9, 11, 6)),
        ]
    else:  # h >= 6 (ALL even t >= 12):
        rows = []
        for u in range(h):
            if u <= h - 6:
                perm = (0, 1, 2, 3, 4, 5, 11, 10, 9, 8, 7, 6)
            elif u == h - 5:
                perm = (0, 1, 2, 3, 4, 5, 11, 10, 9, 8, 6, 7)
            elif u == h - 4:
                perm = (0, 1, 2, 3, 4, 5, 11, 10, 7, 8, 6, 9)
            elif u == h - 3:
                perm = (0, 1, 2, 3, 4, 5, 10, 9, 8, 7, 6, 11)
            elif u == h - 2:
                perm = (0, 1, 2, 3, 9, 4, 10, 5, 8, 7, 6, 11)
            else:
                perm = (0, 1, 2, 5, 3, 4, 10, 9, 8, 7, 6, 11)
            rows.append((u, 2 * u, perm))
    # Expand symmetric hi = (lo + 6) % 12:
    full_rows = []
    for u, a, p_lo in rows:
        p_hi = tuple((p + 6) % 12 for p in p_lo)
        full_rows.append((u, a, p_lo))
        full_rows.append((h + u, a, p_hi))
    return beta_from_rows(2 * h, 12, full_rows)


def traded_noncirculant_12_3(m: int, k: int) -> tuple[list[int], list[int], list[int], list[int], list[tuple[int, int]]]:
    """Connected 3-regular non-circulant bipartite core G_trade (3|m, 2|k) or dual G_trade^op (3|k, 2|m) on n=12."""
    A, B, C, D = lift_core_pair_2_3_t3(m, 12, k, T3_G2_GC3_BETAS[12])
    edges = set(circulant_edges(12, 3))
    removed = {(1, 2), (5, 6), (7, 9)}
    added = {(1, 6), (5, 9), (7, 2)}
    assert removed.issubset(edges) and edges.isdisjoint(added)
    trade_edges = (edges - removed) | added
    if m % 3 == 0 and k % 2 == 0:
        return A, B, C, D, sorted(trade_edges)
    dual_edges = {((-v) % 12, (-u) % 12) for u, v in trade_edges}
    return A, B, C, D, sorted(dual_edges)


def shared_neighbor_signature(n: int, edges: list[tuple[int, int]], threshold: int = 2) -> list[int]:
    """Count for each B-vertex how many other B-vertices share at least `threshold` C-neighbors."""
    nbrs = [set() for _ in range(n)]
    for i, j in edges:
        nbrs[i].add(j)
    return [sum(1 for j in range(n) if j != i and len(nbrs[i] & nbrs[j]) >= threshold) for i in range(n)]


def run_suite() -> dict:
    checks = 0
    counts = {
        "r12_circulants": 0,
        "noncirculant_12_3_trade": 0,
        "twisted_odd_covers": 0,
        "kaa_blowups": 0,
    }

    # 1. r = 12 (h = 1..4 and 6..15 -> t in {2,4,6,8} and 12..30 even)
    for h in [1, 2, 3, 4] + list(range(6, 16)):
        t = 2 * h
        n = 12 * t
        b = beta_r12_even_t(h)
        check_core_pair(n, t, 1, t, b)
        es = circulant_edges(n, t)
        for m, k in [(t, 1), (1, t)]:
            A, B, C, D = lift_core_pair_1_t(m, n, t, k, b)
            ok, msg = verify_general_bipartite_ala(m, n, t, k, A, B, C, D, es)
            assert ok, f"r=12 h={h} m={m} k={k}: {msg}"
            counts["r12_circulants"] += 1
            checks += 1
        if h <= 6:
            for m, k in [(2 * t, 3), (3, 2 * t)]:
                A, B, C, D = lift_core_pair_1_t(m, n, t, k, b)
                ok, msg = verify_general_bipartite_ala(m, n, t, k, A, B, C, D, es)
                assert ok, f"r=12 h={h} m={m} k={k}: {msg}"
                counts["r12_circulants"] += 1
                checks += 1

    # 2. Direct 3-edge non-circulant traded core on n=12, t=3 + proof of non-isomorphism
    circ_sig = shared_neighbor_signature(12, circulant_edges(12, 3), threshold=2)
    assert circ_sig == [2] * 12
    for m, k in [(3, 2), (2, 3), (6, 4), (4, 6), (9, 8), (8, 9), (15, 14)]:
        A, B, C, D, es = traded_noncirculant_12_3(m, k)
        if m == 3 and k == 2:
            trade_sig = shared_neighbor_signature(12, es, threshold=2)
            assert sorted(trade_sig) != sorted(circ_sig)
        ok, msg = verify_general_bipartite_ala(m, 12, 3, k, A, B, C, D, es)
        assert ok, f"traded_12_3 m={m} k={k}: {msg}"
        counts["noncirculant_12_3_trade"] += 1
        checks += 1

    # 3. Twisted odd s-fold covers + K_{a,a}-blowups on base Circulant & Traded families
    base_generators = [
        ("Circ_8_4", 8, 4, beta_r2_even_t(2), [(4, 1), (8, 3), (1, 4)]),
        ("Circ_16_4", 16, 4, beta_r4_even_t(2), [(4, 1), (1, 4), (4, 3)]),
        ("Circ_24_6", 24, 6, beta_r4_even_t(3), [(6, 1), (1, 6)]),
        ("Circ_12_2", 12, 2, beta_t2_even_r(3), [(2, 1), (1, 2), (4, 3)]),
        ("Circ_36_6", 36, 6, beta_r6_even_t(3), [(6, 1), (1, 6)]),
        ("Circ_48_6", 48, 6, beta_r8_even_t(3), [(6, 1), (1, 6)]),
    ]
    for name, n, t, beta, mk_list in base_generators:
        es = circulant_edges(n, t)
        for m, k in mk_list:
            A, B, C, D = lift_core_pair_1_t(m, n, t, k, beta)
            for s in [3, 5]:
                if n * s > 150 and s == 5:
                    continue
                A2, B2, C2, D2, E2 = twisted_odd_cover(A, B, C, D, es, s)
                ok, msg = verify_general_bipartite_ala(m, n * s, t, k, A2, B2, C2, D2, E2)
                assert ok, f"{name} s={s}: {msg}"
                counts["twisted_odd_covers"] += 1
                checks += 1
                if n * s <= 60:
                    for a in [2, 3]:
                        A3, B3, C3, D3, E3 = kaa_blowup(A2, B2, C2, D2, E2, a)
                        ok2, msg2 = verify_general_bipartite_ala(a * m, a * n * s, a * t, a * k, A3, B3, C3, D3, E3)
                        assert ok2, f"{name} s={s} a={a}: {msg2}"
                        counts["kaa_blowups"] += 1
                        checks += 1

    # Also test twisted odd covers & blowups directly on Circ_{12}(3) and traded_12_3
    A_t, B_t, C_t, D_t, E_t = traded_noncirculant_12_3(3, 2)
    for s in [3, 5, 7]:
        A2, B2, C2, D2, E2 = twisted_odd_cover(A_t, B_t, C_t, D_t, E_t, s)
        ok, msg = verify_general_bipartite_ala(3, 12 * s, 3, 2, A2, B2, C2, D2, E2)
        assert ok, msg
        counts["twisted_odd_covers"] += 1
        checks += 1
        if s == 3:
            A3, B3, C3, D3, E3 = kaa_blowup(A2, B2, C2, D2, E2, 2)
            ok2, msg2 = verify_general_bipartite_ala(6, 72, 6, 4, A3, B3, C3, D3, E3)
            assert ok2, msg2
            counts["kaa_blowups"] += 1
            checks += 1

    # Negative tests: broken non-regularity & disconnected core rejection
    _, _, _, _, es_bad = traded_noncirculant_12_3(3, 2)
    es_bad[0] = (es_bad[0][0], (es_bad[0][1] + 1) % 12)
    assert not verify_general_bipartite_ala(3, 12, 3, 2, A_t, B_t, C_t, D_t, es_bad)[0]

    es_disc = [(i, (i + s) % 6) for i in range(6) for s in range(2)] + [(6 + i, 6 + (i + s) % 6) for i in range(6) for s in range(2)]
    assert not verify_general_bipartite_ala(3, 12, 2, 2, A_t, B_t, C_t, D_t, es_disc, require_connected=True)[0]

    report = {
        "checks": checks,
        "failures": 0,
        "negative_tests_rejected": 2,
        "counts_by_family": counts,
        "circ_12_3_shared_nbr_sig": circ_sig,
        "traded_12_3_shared_nbr_sig": trade_sig,
    }
    return report


if __name__ == "__main__":
    summary = run_suite()
    if "--no-save" not in sys.argv:
        res_dir = Path(__file__).resolve().parent / "results"
        res_dir.mkdir(parents=True, exist_ok=True)
        out_path = res_dir / "noncirculant_and_r12_validation.json"
        out_path.write_text(json.dumps(summary, indent=2), encoding="utf-8")
    print(json.dumps(summary, indent=2))
