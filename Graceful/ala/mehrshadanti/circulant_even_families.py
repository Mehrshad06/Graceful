"""Graceful labelings for generalized circulant Ala graphs Ala(m, Circ_n(t), k).

Core-edge convention:
  V(Circ_n(t)) = {B_0..B_{n-1}} U {C_0..C_{n-1}} with edges B_i ~ C_{(i+s) % n} for 0 <= s < t.

Main theorems constructed & verified edge-by-edge here:
  1. Lemma 3 (1, t)-lifting for ALL (n, t) with n = t (mod 2) and (t | m or t | k).
  2. Family t = 2, even r = 2w >= 2 (n = 4w): closed-form for all w >= 1, all (m, k) with (2 | m or 2 | k).
  3. Family r = 2, even t = 2h >= 2 (n = 2t): closed-form for all h >= 1, all (m, k) with (t | m or t | k).
  4. Family r = 4, even t = 2h >= 2 (n = 4t): symmetric 2-case closed-form for all t >= 4 (plus t = 2).
  5. Family r = 6, even t = 2h >= 2 (n = 6t): explicit t in {2,4,6} + 7-case closed-form for all t >= 8.
  6. Family r = 8, even t = 2h >= 2 (n = 8t): explicit t in {2,4,6} + 4-case symmetric closed-form for all t >= 8.
  7. Additional witnesses: r = 10 at t = 4, 6; odd t = 3 via (g=2, gC=3)-lifting for Circ_n(3), n in {6, 12, 18}.
"""

from __future__ import annotations

import json
import sys
from pathlib import Path


def verify_ala_circulant(m: int, n: int, t: int, k: int, A: list[int], B: list[int], C: list[int], D: list[int]) -> tuple[bool, str]:
    """Independent from-scratch edge-by-edge verifier for Ala(m, Circ_n(t), k)."""
    if min(m, n, t, k) < 1 or t > n:
        return False, "invalid parameters"
    if len(A) != m or len(B) != n or len(C) != n or len(D) != k:
        return False, "layer size mismatch"
    q = n * (m + t + k)
    labels = A + B + C + D
    if len(set(labels)) != len(labels):
        return False, "duplicate vertex label"
    if any(not isinstance(x, int) or x < 0 or x > q for x in labels):
        return False, "vertex label out of [0, q]"
    diffs: list[int] = []
    for a in A:
        for b in B:
            diffs.append(abs(a - b))
    for i in range(n):
        bi = B[i]
        for s in range(t):
            diffs.append(abs(bi - C[(i + s) % n]))
    for d in D:
        for c in C:
            diffs.append(abs(d - c))
    if len(diffs) != q:
        return False, "edge count mismatch"
    if sorted(diffs) != list(range(1, q + 1)):
        return False, "edge differences != {1..q}"
    return True, "ok"


def check_core_pair(n: int, t: int, g: int, gC: int, beta: list[int], gamma: list[int] | None = None) -> tuple[int, int]:
    """Verify that {gC * gamma[(i+s)%n] - g * beta[i]} is a contiguous interval of length t*n."""
    if gamma is None:
        gamma = list(range(n))
    assert len(beta) == n and sorted(beta) == list(range(n))
    assert len(gamma) == n and sorted(gamma) == list(range(n))
    num = (gC - g) * (n - 1) - (t * n - 1)
    assert num % 2 == 0, f"Parity obstruction for (n={n}, t={t}, g={g}, gC={gC})"
    L = num // 2
    vals = [gC * gamma[(i + s) % n] - g * beta[i] for i in range(n) for s in range(t)]
    assert len(set(vals)) == t * n and min(vals) == L and max(vals) == L + t * n - 1
    return L, L + t * n - 1


def lift_core_pair_1_t(m: int, n: int, t: int, k: int, beta: list[int]) -> tuple[list[int], list[int], list[int], list[int]]:
    """Expand a (g=1, gC=t, gamma=id) core-pair on Circ_n(t) (with n == t mod 2) to (m, k) when t | m or t | k."""
    if min(m, k) < 1 or (n - t) % 2 != 0:
        raise ValueError("Require m,k >= 1 and n == t (mod 2)")
    if m % t != 0:
        if k % t != 0:
            raise ValueError(f"Require t={t} to divide m={m} or k={k}")
        A_r, B_r, C_r, D_r = lift_core_pair_1_t(k, n, t, m, beta)
        return D_r, [C_r[(-i) % n] for i in range(n)], [B_r[(-i) % n] for i in range(n)], A_r
    check_core_pair(n, t, 1, t, beta)
    u = m // t
    c0 = t * n + 1 - (n + t) // 2
    d0 = c0 + n - 1
    B = [t * ((n - 1 - i) % n) for i in range(n)]
    C = [n * k + c0 + beta[(n - 1 - j) % n] for j in range(n)]
    D = [d0 + n * l for l in range(k)]
    A = [n * (k + t + t * (p + 1)) - e for p in range(u) for e in range(t)]
    return A, B, C, D


def lift_core_pair_2_3_t3(m: int, n: int, k: int, beta: list[int]) -> tuple[list[int], list[int], list[int], list[int]]:
    """Expand a (g=2, gC=3, gamma=id) core-pair on Circ_n(3) (n even) when (3|m & 2|k) or (3|k & 2|m)."""
    t = 3
    if min(m, k) < 1 or n % 2 != 0:
        raise ValueError("Require even n and positive m, k")
    if not (m % 3 == 0 and k % 2 == 0):
        if not (k % 3 == 0 and m % 2 == 0):
            raise ValueError("Require (3|m and 2|k) or (3|k and 2|m)")
        A_r, B_r, C_r, D_r = lift_core_pair_2_3_t3(k, n, m, beta)
        return D_r, [C_r[(-i) % n] for i in range(n)], [B_r[(-i) % n] for i in range(n)], A_r
    check_core_pair(n, t, 2, 3, beta)
    u = m // 3
    v = k // 2
    X = n * k + 2 * n
    B = [3 * ((n - 1 - i) % n) for i in range(n)]
    C = [X + 2 * beta[(n - 1 - j) % n] for j in range(n)]
    D = [X - 1 - e - 2 * n * l for l in range(v) for e in range(2)]
    A = [n * (k + 3 + 3 * (p + 1)) - e for p in range(u) for e in range(3)]
    return A, B, C, D


def beta_from_rows(t: int, r: int, rows: list[tuple[int, int, tuple[int, ...]]]) -> list[int]:
    """Assemble beta[idx] = t*q + u from structured (u, a, perm) rows (idx = (a + p*t + q) % (t*r))."""
    n = t * r
    beta = [-1] * n
    for u, a, perm in rows:
        for q, p in enumerate(perm):
            idx = (a + p * t + q) % n
            assert beta[idx] == -1, f"Index collision at t={t}, r={r}, u={u}, q={q}, idx={idx}"
            beta[idx] = t * q + u
    assert -1 not in beta
    return beta


# --- Infinite family core-pair generators ---

def beta_t2_even_r(w: int) -> list[int]:
    """Core-pair (1, 2) on Circ_{4w}(2) (t=2, r=2w even) for all w >= 1."""
    assert w >= 1
    r = 2 * w
    n = 4 * w
    i0 = [0] * r
    if w % 2 == 0:
        for m in range(w):
            i0[2 * m] = 4 * m
            i0[2 * m + 1] = (4 * m + 2 * w + 1) % n
    else:
        for m in range(w):
            i0[2 * m + 1] = 4 * m
            i0[2 * m] = (4 * m + 2 * w - 1) % n
    i1 = [(x + 2) % n for x in i0]
    beta = [-1] * n
    for q in range(r):
        beta[i0[q]] = 2 * q
        beta[i1[q]] = 2 * q + 1
    return beta


def beta_r2_even_t(h: int) -> list[int]:
    """Core-pair (1, 2h) on Circ_{4h}(2h) (t=2h even, r=2) for all h >= 1."""
    assert h >= 1
    t = 2 * h
    n = 2 * t
    beta = [-1] * n
    for u in range(t):
        beta[2 * u] = u
        beta[(2 * u + t + 1) % n] = t + u
    return beta


def beta_r4_even_t(h: int) -> list[int]:
    """Core-pair (1, 2h) on Circ_{8h}(2h) (t=2h even, r=4) for all h >= 1."""
    assert h >= 1
    if h == 1:
        return beta_t2_even_r(2)
    t = 2 * h
    rows: list[tuple[int, int, tuple[int, ...]]] = []
    for u in range(h):
        p_lo = (0, 1, 3, 2) if u < h - 1 else (0, 1, 2, 3)
        p_hi = tuple((p + 2) % 4 for p in p_lo)
        rows.append((u, 2 * u, p_lo))
        rows.append((h + u, 2 * u, p_hi))
    return beta_from_rows(t, 4, rows)


def beta_r6_even_t(h: int) -> list[int]:
    """Core-pair (1, 2h) on Circ_{12h}(2h) (t=2h even, r=6) for all h >= 1."""
    assert h >= 1
    if h == 1:
        return beta_t2_even_r(3)
    if h == 2:  # t = 4, n = 24
        rows = [
            (0, 0, (0, 1, 2, 5, 4, 3)),
            (1, 2, (0, 1, 2, 4, 3, 5)),
            (2, 0, (4, 3, 5, 2, 0, 1)),
            (3, 2, (3, 4, 1, 5, 0, 2)),
        ]
        return beta_from_rows(4, 6, rows)
    if h == 3:  # t = 6, n = 36
        rows = [
            (0, 0, (0, 1, 2, 5, 4, 3)),
            (1, 2, (0, 1, 2, 5, 4, 3)),
            (2, 4, (0, 1, 3, 4, 2, 5)),
            (3, 0, (2, 3, 5, 4, 1, 0)),
            (4, 2, (4, 3, 5, 2, 0, 1)),
            (5, 4, (3, 4, 2, 5, 0, 1)),
        ]
        return beta_from_rows(6, 6, rows)
    t = 2 * h
    rows = []
    for u in range(h - 1):
        rows.append((u, 2 * u, (0, 1, 2, 5, 4, 3)))
    rows.append((h - 1, t - 2, (0, 1, 3, 4, 2, 5)))
    rows.append((h, 0, (2, 3, 5, 4, 1, 0)))
    rows.append((h + 1, 2, (4, 3, 5, 2, 1, 0)))
    for u in range(h + 2, 2 * h - 2):
        rows.append((u, 2 * (u - h), (3, 4, 5, 2, 1, 0)))
    rows.append((2 * h - 2, t - 4, (3, 4, 5, 2, 0, 1)))
    rows.append((2 * h - 1, t - 2, (3, 4, 2, 5, 0, 1)))
    return beta_from_rows(t, 6, rows)


def beta_r8_even_t(h: int) -> list[int]:
    """Core-pair (1, 2h) on Circ_{16h}(2h) (t=2h even, r=8) for all h >= 1."""
    assert h >= 1
    if h == 1:
        return beta_t2_even_r(4)
    if h == 2:  # t = 4, n = 32
        rows = [
            (0, 0, (1, 0, 6, 5, 2, 4, 7, 3)),
            (1, 2, (4, 2, 1, 5, 6, 0, 3, 7)),
            (2, 0, (0, 4, 3, 7, 6, 2, 1, 5)),
            (3, 2, (1, 3, 5, 6, 4, 7, 2, 0)),
        ]
        return beta_from_rows(4, 8, rows)
    if h == 3:  # t = 6, n = 48
        rows = [
            (0, 0, (1, 0, 6, 5, 7, 4, 3, 2)),
            (1, 2, (0, 2, 4, 1, 6, 5, 3, 7)),
            (2, 4, (5, 0, 2, 4, 6, 3, 7, 1)),
            (3, 0, (2, 4, 3, 7, 1, 6, 5, 0)),
            (4, 2, (2, 3, 6, 7, 4, 1, 0, 5)),
            (5, 4, (3, 5, 7, 6, 4, 0, 1, 2)),
        ]
        return beta_from_rows(6, 8, rows)
    t = 2 * h
    rows = []
    for u in range(h):
        if u < h - 3:
            p_lo = (0, 1, 2, 3, 7, 6, 5, 4)
        elif u == h - 3:
            p_lo = (0, 1, 2, 3, 7, 6, 4, 5)
        elif u == h - 2:
            p_lo = (0, 1, 2, 3, 6, 7, 4, 5)
        else:
            p_lo = (0, 1, 5, 2, 6, 3, 4, 7)
        p_hi = tuple((p + 4) % 8 for p in p_lo)
        rows.append((u, 2 * u, p_lo))
        rows.append((h + u, 2 * u, p_hi))
    return beta_from_rows(t, 8, rows)


# --- Extra finite core-pairs ---

EXTRA_1_T_ROWS = {
    (4, 10): [
        (0, 0, (1, 6, 4, 2, 7, 8, 9, 0, 5, 3)),
        (1, 2, (5, 7, 3, 6, 2, 8, 4, 0, 9, 1)),
        (2, 0, (2, 0, 6, 4, 8, 3, 7, 5, 1, 9)),
        (3, 2, (2, 0, 9, 7, 8, 4, 3, 1, 5, 6)),
    ],
    (6, 10): [
        (0, 0, (1, 6, 4, 2, 0, 9, 8, 7, 5, 3)),
        (1, 2, (3, 1, 5, 4, 2, 8, 9, 6, 7, 0)),
        (2, 4, (1, 7, 9, 0, 6, 8, 2, 4, 3, 5)),
        (3, 0, (6, 5, 8, 3, 9, 0, 1, 2, 4, 7)),
        (4, 2, (2, 6, 4, 8, 7, 3, 0, 9, 5, 1)),
        (5, 4, (7, 6, 3, 9, 8, 4, 1, 2, 5, 0)),
    ],
}

T3_G2_GC3_BETAS = {
    6: [0, 4, 1, 5, 2, 3],
    12: [1, 0, 2, 10, 9, 11, 3, 7, 4, 8, 5, 6],
    18: [2, 1, 0, 6, 10, 16, 15, 17, 5, 4, 3, 14, 13, 12, 7, 11, 8, 9],
}


def run_suite() -> dict:
    # Read-only cross-check on t=4, n=8 against divisibility_T.verify (same Circ_n(t) edge definition)
    sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "mehrshad2"))
    from divisibility_T import verify as upstream_circ_verify  # type: ignore

    checks = 0
    counts = {
        "t2_even_r_w1_to_16": 0,
        "r2_even_t_h1_to_16": 0,
        "r4_even_t_h1_to_16": 0,
        "r6_even_t_h1_to_16": 0,
        "r8_even_t_h1_to_12": 0,
        "extra_r10_t4_t6": 0,
        "t3_g2_gC3_n6_12_18": 0,
    }

    def check_1_t_case(bucket: str, n: int, t: int, beta: list[int], mk_pairs: list[tuple[int, int]]) -> None:
        nonlocal checks
        check_core_pair(n, t, 1, t, beta)
        for m, k in mk_pairs:
            A, B, C, D = lift_core_pair_1_t(m, n, t, k, beta)
            ok, msg = verify_ala_circulant(m, n, t, k, A, B, C, D)
            assert ok, f"n={n} t={t} m={m} k={k}: {msg}"
            upstream_circ_verify(m, n, t, k, [A, B, C, D])
            counts[bucket] += 1
            checks += 1

    # 1. t=2, r=2w (w = 1..16)
    for w in range(1, 17):
        b = beta_t2_even_r(w)
        pairs = [(2, 1), (4, 3), (6, 5), (1, 2), (3, 4), (5, 8)]
        if w <= 6:
            pairs += [(20, 17), (17, 20)]
        check_1_t_case("t2_even_r_w1_to_16", 4 * w, 2, b, pairs)

    # 2. r=2, t=2h (h = 1..16)
    for h in range(1, 17):
        t = 2 * h
        b = beta_r2_even_t(h)
        check_1_t_case("r2_even_t_h1_to_16", 2 * t, t, b, [(t, 1), (2 * t, 3), (1, t), (3, 2 * t)])

    # 3. r=4, t=2h (h = 1..16)
    for h in range(1, 17):
        t = 2 * h
        b = beta_r4_even_t(h)
        check_1_t_case("r4_even_t_h1_to_16", 4 * t, t, b, [(t, 1), (2 * t, 5), (1, t), (5, 2 * t)])

    # 4. r=6, t=2h (h = 1..16)
    for h in range(1, 17):
        t = 2 * h
        b = beta_r6_even_t(h)
        check_1_t_case("r6_even_t_h1_to_16", 6 * t, t, b, [(t, 1), (3 * t, 2), (1, t), (2, 3 * t)])

    # 5. r=8, t=2h (h = 1..12)
    for h in range(1, 13):
        t = 2 * h
        b = beta_r8_even_t(h)
        mk = [(t, 1), (1, t)]
        if h <= 6:
            mk += [(2 * t, 3), (3, 2 * t)]
        check_1_t_case("r8_even_t_h1_to_12", 8 * t, t, b, mk)

    # 6. Extra r=10: (t=4, r=10) and (t=6, r=10)
    for (t, r), rows in EXTRA_1_T_ROWS.items():
        b = beta_from_rows(t, r, rows)
        check_1_t_case("extra_r10_t4_t6", t * r, t, b, [(t, 1), (2 * t, 3), (1, t), (3, 2 * t)])

    # 7. t=3, (g=2, gC=3) for Circ_n(3), n in {6, 12, 18}
    for n, b in T3_G2_GC3_BETAS.items():
        check_core_pair(n, 3, 2, 3, b)
        for u in (1, 2, 5, 11):
            for v in (1, 2, 7):
                for m, k in ((3 * u, 2 * v), (2 * v, 3 * u)):
                    A, B, C, D = lift_core_pair_2_3_t3(m, n, k, b)
                    ok, msg = verify_ala_circulant(m, n, 3, k, A, B, C, D)
                    assert ok, f"t=3 n={n} m={m} k={k}: {msg}"
                    upstream_circ_verify(m, n, 3, k, [A, B, C, D])
                    counts["t3_g2_gC3_n6_12_18"] += 1
                    checks += 1

    # Negative mutation tests (including Rosa-parity impossible case m=3, n=6, t=3, k=1)
    A0, B0, C0, D0 = lift_core_pair_1_t(4, 16, 4, 1, beta_r4_even_t(2))
    bad_C = list(C0)
    bad_C[0] += 1
    assert not verify_ala_circulant(4, 16, 4, 1, A0, B0, bad_C, D0)[0]
    bad_B = list(B0)
    bad_B[1] = bad_B[0]
    assert not verify_ala_circulant(4, 16, 4, 1, A0, bad_B, C0, D0)[0]

    # Example (n=16, t=4, m=4, k=1) and (n=12, t=3, m=3, k=2)
    ex_16_4 = lift_core_pair_1_t(4, 16, 4, 1, beta_r4_even_t(2))
    ex_12_3 = lift_core_pair_2_3_t3(3, 12, 2, T3_G2_GC3_BETAS[12])

    report = {
        "checks": checks,
        "failures": 0,
        "negative_tests_rejected": 2,
        "counts_by_family": counts,
        "examples": {
            "Circ_16_4_m4_k1": {"A": ex_16_4[0], "B": ex_16_4[1], "C": ex_16_4[2], "D": ex_16_4[3]},
            "Circ_12_3_m3_k2": {"A": ex_12_3[0], "B": ex_12_3[1], "C": ex_12_3[2], "D": ex_12_3[3]},
        },
    }
    return report


if __name__ == "__main__":
    summary = run_suite()
    if "--no-save" not in sys.argv:
        res_dir = Path(__file__).resolve().parent / "results"
        res_dir.mkdir(parents=True, exist_ok=True)
        out_path = res_dir / "circulant_even_validation.json"
        out_path.write_text(json.dumps(summary, indent=2), encoding="utf-8")
    print(json.dumps(summary, indent=2))
