"""Extensions beyond kaheni_presentation.pdf for generalized Ala graphs.

Covers:
1. Complete all-r, even-t >= 2, arbitrary-k closed-form theorem for G = r * K_{t,t} (t | m or t | k),
   with strict B < D < C < A (and dual C < A < B < D) layer separation.
2. Universal 3-edge connected trade on r = 3 (extended via twisted_odd_cover + K_{a,a}-blowup
   to connected (a*t)-regular non-circulant cores on n = 3*a*s*t vertices).
3. Universal closed-form Skolem construction for n = 4*s + t^2-blowup proving
   Ala(t*u, 4s*K_{t,t}, t) and Ala(t, 4s*K_{t,t}, t*v) for ALL s, t, u, v >= 1 (including odd t).
4. Extensions of 2*K_{3,3}, Circ_8(4) (Thm 7), and Noncirc_8(4) (Thm 8) outside original
   divisibility hypotheses, plus twisted odd covers & K_{a,a}-blowups of Thm 7 & Thm 8.
"""

from __future__ import annotations

import json
import sys
from pathlib import Path

from noncirculant_and_r12_families import (
    circulant_edges,
    kaa_blowup,
    shared_neighbor_signature,
    twisted_odd_cover,
    verify_general_bipartite_ala,
)


def rktt_edges(r: int, t: int) -> list[tuple[int, int]]:
    """Disjoint union of r copies of K_{t,t} on n = t*r vertices per side."""
    return [(c * t + i, c * t + j) for c in range(r) for i in range(t) for j in range(t)]


def noncirc_8_4_edges() -> list[tuple[int, int]]:
    """Non-circulant connected 4-regular core on n = 8 from kaheni_presentation Theorem 8."""
    rows = [
        [0, 1, 2, 3],
        [0, 1, 6, 7],
        [2, 3, 4, 5],
        [0, 1, 6, 7],
        [2, 3, 4, 5],
        [0, 1, 6, 7],
        [2, 3, 4, 5],
        [4, 5, 6, 7],
    ]
    return [(i, j) for i in range(8) for j in rows[i]]


def noncirc_8_4_transposed_edges() -> list[tuple[int, int]]:
    """Transposed non-circulant core G_nc^T = (V_C, V_B; E^T)."""
    return [(j, i) for i, j in noncirc_8_4_edges()]


# --- Theorem 1: r * K_{t,t}, ALL r >= 2, ALL even t = 2h >= 2, t | m or t | k, arbitrary k >= 1 ---

def construct_rktt_even_t(t: int, r: int, m: int, k: int) -> tuple[list[int], list[int], list[int], list[int]]:
    """Graceful labeling of Ala(m, r*K_{t,t}, k) for all r >= 2, even t >= 2, (t|m or t|k), any other outer >= 1."""
    if min(t, r, m, k) < 1 or r < 2 or t % 2 != 0:
        raise ValueError("Require r >= 2, even t >= 2, positive m, k")
    if m % t != 0:
        if k % t != 0:
            raise ValueError(f"Require t={t} to divide m={m} or k={k}")
        A_r, B_r, C_r, D_r = construct_rktt_even_t(t, r, k, m)
        return D_r, C_r, B_r, A_r
    h = t // 2
    n = t * r
    u_cnt = m // t
    c0 = t * n + 1 - (n + t) // 2
    d0 = c0 + n - 1
    A = [n * (k + t + t * (p + 1)) - e for p in range(u_cnt) for e in range(t)]
    D = [d0 + n * l for l in range(k)]
    B: list[int] = []
    C: list[int] = []
    for i in range(r):
        Vi = [i + r * j for j in range(t)]
        Ui = list(range(h * i, h * (i + 1))) + list(range(h * (i + r), h * (i + r + 1)))
        B.extend(t * (n - 1 - v) for v in Vi)
        C.extend(n * k + c0 + (n - 1 - u) for u in Ui)
    return A, B, C, D


# --- Theorem 2: Connected r = 3s non-circulant cores for even t = 2h >= 2 ---

def construct_connected_3s_even_t(
    t: int, s: int, m: int, k: int
) -> tuple[list[int], list[int], list[int], list[int], list[tuple[int, int]]]:
    """Connected t-regular non-circulant core on n = 3*s*t (odd s >= 1, even t = 2h >= 2, t|m or t|k)."""
    if s < 1 or s % 2 == 0 or t < 2 or t % 2 != 0:
        raise ValueError("Require odd s >= 1 and even t >= 2")
    h = t // 2
    A, B, C, D = construct_rktt_even_t(t, 3, m, k)
    base_edges = set(rktt_edges(3, t))
    removed = {(0, h), (t, t), (2 * t, 2 * t + h)}
    added = {(0, t), (t, 2 * t + h), (2 * t, h)}
    assert removed.issubset(base_edges) and base_edges.isdisjoint(added)
    conn_edges = sorted((base_edges - removed) | added)
    if m % t != 0:
        conn_edges = sorted((j, i) for i, j in conn_edges)
    if s == 1:
        return A, B, C, D, conn_edges
    return twisted_odd_cover(A, B, C, D, conn_edges, s)


# --- Theorem 3: Universal Skolem n = 4s + t^2-blowup for Ala(t*u, 4s*K_{t,t}, t) ---

def skolem_4s_universal(s: int) -> list[tuple[int, int]]:
    """Explicit Skolem partition of {1..8s} into 4s pairs (a_d, a_d + d) for 1 <= d <= 4s, ALL s >= 1."""
    if s < 1:
        raise ValueError("Require s >= 1")
    pairs: dict[int, tuple[int, int]] = {}
    for r in range(1, 2 * s + 1):
        a, b = 4 * s + r - 1, 8 * s - r + 1
        pairs[b - a] = (a, b)
    pairs[4 * s - 1] = (2 * s + 1, 6 * s)
    if s == 1:
        pairs[1] = (1, 2)
    else:
        for r in range(1, s):
            a, b = r, 4 * s - 1 - r
            pairs[b - a] = (a, b)
        pairs[2 * s - 1] = (2 * s, 4 * s - 1)
        pairs[1] = (s, s + 1)
        for j in range(s - 2):
            a, b = s + 2 + j, 3 * s - 1 - j
            pairs[b - a] = (a, b)
    return [pairs[d] for d in range(1, 4 * s + 1)]


def skolem_4s_base_separated(s: int, u: int) -> tuple[list[int], list[int], list[int], list[int]]:
    """Strictly layered (B < D < C < A) graceful labeling of Ala(u, 4s*K_{1,1}, 1) for ALL s, u >= 1."""
    if s < 1 or u < 1:
        raise ValueError("Require s, u >= 1")
    n = 4 * s
    pairs = skolem_4s_universal(s)
    B = list(range(n))
    D = [n]
    C = [0] * n
    for d, (a_d, _) in enumerate(pairs, start=1):
        C[n - d] = n + a_d
    A = [(3 + j) * n for j in range(u)]
    return A, B, C, D


def construct_4s_ktt_skolem_blowup(t: int, s: int, u: int, reverse: bool = False) -> tuple[list[int], list[int], list[int], list[int]]:
    """Graceful labeling of Ala(t*u, 4s*K_{t,t}, t) (or reversed Ala(t, 4s*K_{t,t}, t*u)) for ALL t, s, u >= 1."""
    if min(t, s, u) < 1:
        raise ValueError("Require positive t, s, u")
    A0, B0, C0, D0 = skolem_4s_base_separated(s, u)
    if reverse:
        A0, B0, C0, D0 = D0, C0, B0, A0
    t2 = t * t
    if max(B0) < min(D0) and max(D0) < min(C0) and max(C0) < min(A0):
        hi = lambda layer: [t2 * y - t * j for y in layer for j in range(t)]
        lo = lambda layer: [t2 * x + i for x in layer for i in range(t)]
        return hi(A0), lo(B0), hi(C0), lo(D0)
    # Reversed ordering C0 < A0 < B0 < D0: {B0, D0} > {A0, C0}
    hi = lambda layer: [t2 * y - t * j for y in layer for j in range(t)]
    lo = lambda layer: [t2 * x + i for x in layer for i in range(t)]
    return lo(A0), hi(B0), lo(C0), hi(D0)


# --- Theorem 4: Small-degree core extensions & connected Thm 7/8 blowups ---

def construct_2k33_even_m(m: int, k: int) -> tuple[list[int], list[int], list[int], list[int]]:
    """Graceful labeling of Ala(m, 2*K_{3,3}, k) for (even m >= 2, k in {1,3,5}) or (m in {1,3,5}, even k >= 2)."""
    if min(m, k) < 1:
        raise ValueError("Require positive m, k")
    if k in (1, 3, 5) and m % 2 == 0:
        n = 6
        q0 = n * (2 + 3 + k)
        B = [0, 2, 4, 6, 8, 10]
        if k == 1:
            C = [13, 21, 5, 24, 16, 30]
            D = [28]
        elif k == 3:
            C = [30, 36, 5, 29, 41, 18]
            D = [14, 16, 12]
        else:
            C = [16, 32, 48, 43, 27, 11]
            D = [58, 9, 54, 7, 56]
        A = [q0 + 12 * p - e for p in range(m // 2) for e in (0, 1)]
        return A, B, C, D
    if m in (1, 3, 5) and k % 2 == 0:
        Ar, Br, Cr, Dr = construct_2k33_even_m(k, m)
        return Dr, Cr, Br, Ar
    raise ValueError("Expected (even m >= 2, k in {1,3,5}) or (m in {1,3,5}, even k >= 2)")


def construct_circ_8_4_small_outer(m: int, k: int) -> tuple[list[int], list[int], list[int], list[int]]:
    """Graceful labeling of Ala(m, Circ_8(4), k) for (k=1, all m>=1), (m=1, all k>=1), (k=2, even m>=2), (m=2, even k>=2)."""
    if min(m, k) < 1:
        raise ValueError("Require positive m, k")
    if k == 1:
        A = [8 * (6 + p) for p in range(m)]
        B = [0, 1, 2, 3, 4, 5, 6, 7]
        C = [10, 13, 32, 40, 25, 22, 39, 33]
        D = [24]
        return A, B, C, D
    if m == 1:
        Ar, Br, Cr, Dr = construct_circ_8_4_small_outer(k, 1)
        return Dr, [Cr[(-i) % 8] for i in range(8)], [Br[(-i) % 8] for i in range(8)], Ar
    if k == 2 and m % 2 == 0:
        A = [64 + 16 * p - e for p in range(m // 2) for e in (0, 1)]
        B = [0, 2, 4, 6, 8, 10, 12, 14]
        C = [32, 48, 31, 39, 49, 34, 50, 33]
        D = [47, 43]
        return A, B, C, D
    if m == 2 and k % 2 == 0:
        Ar, Br, Cr, Dr = construct_circ_8_4_small_outer(k, 2)
        return Dr, [Cr[(-i) % 8] for i in range(8)], [Br[(-i) % 8] for i in range(8)], Ar
    raise ValueError("Unsupported (m, k) for Circ_8(4) small-outer extension")


def construct_noncirc_8_4_small_outer(m: int, k: int) -> tuple[list[int], list[int], list[int], list[int], list[tuple[int, int]]]:
    """Graceful labeling of Ala(m, G_nc, k) for (1,1) or (even m>=2, k=1), and G_nc^T for (m=1, even k>=2)."""
    if min(m, k) < 1:
        raise ValueError("Require positive m, k")
    if m == 1 and k == 1:
        return (
            [45],
            [40, 27, 44, 10, 29, 25, 48, 31],
            [4, 8, 2, 14, 0, 7, 38, 35],
            [47],
            noncirc_8_4_edges(),
        )
    if k == 1 and m % 2 == 0:
        A = [56 + 16 * p - e for p in range(m // 2) for e in (0, 1)]
        B = [0, 6, 14, 4, 12, 2, 10, 8]
        C = [36, 16, 38, 18, 27, 47, 29, 9]
        D = [7]
        return A, B, C, D, noncirc_8_4_edges()
    if m == 1 and k % 2 == 0:
        Ar, Br, Cr, Dr, _ = construct_noncirc_8_4_small_outer(k, 1)
        return Dr, Cr, Br, Ar, noncirc_8_4_transposed_edges()
    raise ValueError("Unsupported (m, k) for Noncirc_8(4) extension")


def construct_thm7_or_8_lifted(
    use_noncirc: bool, s: int, a: int, u: int, k: int, reverse: bool = False
) -> tuple[list[int], list[int], list[int], list[int], list[tuple[int, int]]]:
    """Lift kaheni_presentation Thm 7 (Circ_8(4)) or Thm 8 (Noncirc_8(4)) via twisted odd cover + K_{a,a}-blowup."""
    m = 4 * u
    B = [0, 12, 28, 8, 24, 4, 20, 16]
    C = [8 * k + 27 + x for x in (0, 1, 4, 5, 2, 3, 6, 7)]
    D = [34 + 8 * l for l in range(k)]
    A = [8 * (k + 8 + 4 * p) - e for p in range(u) for e in range(4)]
    edges = noncirc_8_4_edges() if use_noncirc else circulant_edges(8, 4)
    if reverse:
        if use_noncirc:
            edges = noncirc_8_4_transposed_edges()
            A, B, C, D = D, C, B, A
        else:
            A, B, C, D = D, [C[(-i) % 8] for i in range(8)], [B[(-i) % 8] for i in range(8)], A
    A2, B2, C2, D2, E2 = twisted_odd_cover(A, B, C, D, edges, s)
    return kaa_blowup(A2, B2, C2, D2, E2, a)


def run_suite() -> dict:
    checks = 0
    counts = {
        "rktt_even_t": 0,
        "connected_3s_even_t": 0,
        "skolem_4s_blowup": 0,
        "two_k33_extensions": 0,
        "circ_8_4_extensions": 0,
        "noncirc_8_4_extensions": 0,
        "thm7_thm8_twisted_blowups": 0,
    }

    # 1. r * K_{t,t} (all r >= 2, even t >= 2, t | m or t | k, arbitrary other outer)
    for r in [2, 3, 4, 5, 6, 9, 12]:
        for t in [2, 4, 6, 8]:
            es = rktt_edges(r, t)
            for u in [1, 2, 3]:
                for k in [1, 2, 3, 5, 11]:
                    for m1, k1 in ((t * u, k), (k, t * u)):
                        A, B, C, D = construct_rktt_even_t(t, r, m1, k1)
                        ok, msg = verify_general_bipartite_ala(m1, r * t, t, k1, A, B, C, D, es, require_connected=False)
                        assert ok, f"rktt r={r} t={t} m={m1} k={k1}: {msg}"
                        counts["rktt_even_t"] += 1
                        checks += 1

    # 2. Connected 3*s non-circulant cores for even t = 2h >= 2 (+ K_{a,a} blowup)
    for t in [2, 4, 6]:
        for s in [1, 3, 5]:
            for u in [1, 2]:
                for k in [1, 3, 4]:
                    for m1, k1 in ((t * u, k), (k, t * u)):
                        A, B, C, D, es = construct_connected_3s_even_t(t, s, m1, k1)
                        ok, msg = verify_general_bipartite_ala(m1, 3 * s * t, t, k1, A, B, C, D, es, require_connected=True)
                        assert ok, f"conn_3s t={t} s={s} m={m1} k={k1}: {msg}"
                        # Also verify strictly non-circulant for s=1, t>=2:
                        if s == 1 and u == 1 and k == 1 and m1 == t:
                            sig = shared_neighbor_signature(3 * t, es, threshold=t)
                            assert sorted(sig) != [2] * (3 * t)
                        counts["connected_3s_even_t"] += 1
                        checks += 1
                        if s == 1 and t <= 4 and u == 1 and k == 1:
                            A2, B2, C2, D2, E2 = kaa_blowup(A, B, C, D, es, 2)
                            ok2, msg2 = verify_general_bipartite_ala(2 * m1, 6 * t, 2 * t, 2 * k1, A2, B2, C2, D2, E2, require_connected=True)
                            assert ok2, msg2
                            counts["connected_3s_even_t"] += 1
                            checks += 1

    # 3. Skolem 4s base + t^2-blowup for odd & even t >= 1, u >= 1
    for s in range(1, 26):
        n = 4 * s
        es1 = rktt_edges(n, 1)
        for u in [1, 2, 3, 7]:
            A0, B0, C0, D0 = skolem_4s_base_separated(s, u)
            ok, msg = verify_general_bipartite_ala(u, n, 1, 1, A0, B0, C0, D0, es1, require_connected=False)
            assert ok, f"skolem s={s} u={u}: {msg}"
            counts["skolem_4s_blowup"] += 1
            checks += 1
    for s in [1, 2, 3, 4]:
        for t in [1, 2, 3, 5]:
            es_t = rktt_edges(4 * s, t)
            for u in [1, 2, 3]:
                for rev in (False, True):
                    A, B, C, D = construct_4s_ktt_skolem_blowup(t, s, u, reverse=rev)
                    m1, k1 = (t, t * u) if rev else (t * u, t)
                    ok, msg = verify_general_bipartite_ala(m1, 4 * s * t, t, k1, A, B, C, D, es_t, require_connected=False)
                    assert ok, f"skolem_blowup s={s} t={t} u={u} rev={rev}: {msg}"
                    counts["skolem_4s_blowup"] += 1
                    checks += 1

    # 4. 2*K_{3,3} extensions
    es_2k33 = rktt_edges(2, 3)
    for k in [1, 3, 5]:
        for m in [2, 4, 6, 8, 14, 30]:
            A, B, C, D = construct_2k33_even_m(m, k)
            ok, msg = verify_general_bipartite_ala(m, 6, 3, k, A, B, C, D, es_2k33, require_connected=False)
            assert ok, f"2K33 m={m} k={k}: {msg}"
            counts["two_k33_extensions"] += 1
            checks += 1
            A_r, B_r, C_r, D_r = construct_2k33_even_m(k, m)
            ok_r, msg_r = verify_general_bipartite_ala(k, 6, 3, m, A_r, B_r, C_r, D_r, es_2k33, require_connected=False)
            assert ok_r, f"2K33 rev m={k} k={m}: {msg_r}"
            counts["two_k33_extensions"] += 1
            checks += 1

    # 5. Circ_8(4) small-outer extensions
    es_c8 = circulant_edges(8, 4)
    for x in [1, 2, 3, 4, 5, 9, 25]:
        for m, k in ((x, 1), (1, x)):
            A, B, C, D = construct_circ_8_4_small_outer(m, k)
            ok, msg = verify_general_bipartite_ala(m, 8, 4, k, A, B, C, D, es_c8, require_connected=True)
            assert ok, f"Circ8_4 (1) m={m} k={k}: {msg}"
            counts["circ_8_4_extensions"] += 1
            checks += 1
    for x in [2, 4, 6, 8, 12, 24]:
        for m, k in ((x, 2), (2, x)):
            A, B, C, D = construct_circ_8_4_small_outer(m, k)
            ok, msg = verify_general_bipartite_ala(m, 8, 4, k, A, B, C, D, es_c8, require_connected=True)
            assert ok, f"Circ8_4 (2) m={m} k={k}: {msg}"
            counts["circ_8_4_extensions"] += 1
            checks += 1

    # 6. Noncirc_8(4) extensions (including (1,1) and even-m at k=1, transposed dual at m=1)
    for m, k in [(1, 1), (2, 1), (4, 1), (6, 1), (8, 1), (14, 1), (1, 2), (1, 4), (1, 6), (1, 14)]:
        A, B, C, D, es = construct_noncirc_8_4_small_outer(m, k)
        ok, msg = verify_general_bipartite_ala(m, 8, 4, k, A, B, C, D, es, require_connected=True)
        assert ok, f"Noncirc8_4 m={m} k={k}: {msg}"
        counts["noncirc_8_4_extensions"] += 1
        checks += 1

    # 7. Twisted odd s-fold covers + K_{a,a}-blowups of kaheni Thm 7 & Thm 8
    for use_nc in (False, True):
        for s in [3, 5]:
            for u, k, rev in [(1, 1, False), (2, 3, False), (1, 2, True)]:
                for a in [1, 2]:
                    A, B, C, D, es = construct_thm7_or_8_lifted(use_nc, s, a, u, k, reverse=rev)
                    m_eff, k_eff = (a * k, a * 4 * u) if rev else (a * 4 * u, a * k)
                    ok, msg = verify_general_bipartite_ala(m_eff, 8 * s * a, 4 * a, k_eff, A, B, C, D, es, require_connected=True)
                    assert ok, f"thm7/8 nc={use_nc} s={s} a={a}: {msg}"
                    counts["thm7_thm8_twisted_blowups"] += 1
                    checks += 1

    # Negative sanity checks:
    # (a) Reject disconnected r*K_{t,t} when require_connected=True
    A_r, B_r, C_r, D_r = construct_rktt_even_t(4, 3, 4, 1)
    assert not verify_general_bipartite_ala(4, 12, 4, 1, A_r, B_r, C_r, D_r, rktt_edges(3, 4), require_connected=True)[0]
    # (b) Reject mutated Noncirc_8(4) (1,1) label
    A_n, B_n, C_n, D_n, es_n = construct_noncirc_8_4_small_outer(1, 1)
    C_bad = list(C_n)
    C_bad[0] += 1
    assert not verify_general_bipartite_ala(1, 8, 4, 1, A_n, B_n, C_bad, D_n, es_n, require_connected=True)[0]

    report = {
        "checks": checks,
        "failures": 0,
        "negative_tests_rejected": 2,
        "counts_by_family": counts,
        "example_rktt_2_4_m4_k1": list(construct_rktt_even_t(4, 2, 4, 1)),
        "example_skolem_s2_base": list(skolem_4s_base_separated(2, 1)),
        "example_circ8_4_m1_k1": list(construct_circ_8_4_small_outer(1, 1)),
        "example_noncirc8_4_m1_k1": list(construct_noncirc_8_4_small_outer(1, 1)[:4]),
    }
    return report


if __name__ == "__main__":
    summary = run_suite()
    if "--no-save" not in sys.argv:
        res_dir = Path(__file__).resolve().parent / "results"
        res_dir.mkdir(parents=True, exist_ok=True)
        out_path = res_dir / "kaheni_extensions_validation.json"
        out_path.write_text(json.dumps(summary, indent=2), encoding="utf-8")
    print(json.dumps(summary, indent=2))
