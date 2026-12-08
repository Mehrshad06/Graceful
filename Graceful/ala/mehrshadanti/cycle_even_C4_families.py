"""Exact all-(m, k) constructions for even s*C_4 = [2]*(2w), w = 2..12.

Highlights:
  - w = 2 (n = 8, parts = [2, 2, 2, 2]): unconditional closed form for ALL m, k >= 1,
    completing the classification of every simple 2-regular bipartite core on n = 8.
  - w = 3..12 (n = 12..48, 6*C_4 .. 24*C_4): exact 1-low parametric constructions
    valid for ALL m, k >= 1.

Includes both an independent from-scratch verifier and a read-only cross-check
with mehrshad2/general_t2.py::verify, plus negative mutation tests.
"""

from __future__ import annotations

import json
import sys
from pathlib import Path

# Pair tables for w = 2..12:
# For w = 2 (d = 14, C_low = 8): pair index 3 has C = ((0, 8), (8, 10)).
# For w = 3..12 (d = 8w - 2, C_low = 5w - 2): pair 0 has C = ((0, 5w-2), (n, c_p));
# all subsequent entries have C = ((n, c0), (n, c1)) (even if c0 numerically equals 5w-2).
PAIRS_4C4 = [
    ((0, 1), ((8, 16), (8, 14))),
    ((2, 4), ((8, 9), (8, 13))),
    ((3, 5), ((8, 15), (8, 11))),
    ((6, 7), ((0, 8), (8, 10))),
]

PAIRS_BY_W = {
    3: [((6, 7), (13, 29)), ((0, 2), (18, 21)), ((1, 3), (11, 15)), ((4, 8), (13, 28)), ((5, 9), (20, 22)), ((10, 11), (12, 14))],
    4: [((8, 9), (18, 40)), ((0, 2), (27, 30)), ((1, 3), (21, 25)), ((4, 6), (17, 18)), ((5, 7), (22, 28)), ((10, 13), (29, 39)), ((11, 12), (15, 19)), ((14, 15), (16, 20))],
    5: [((10, 11), (23, 50)), ((0, 1), (35, 38)), ((2, 6), (29, 32)), ((3, 4), (25, 28)), ((5, 8), (36, 37)), ((7, 9), (24, 27)), ((12, 16), (23, 26)), ((13, 14), (19, 22)), ((15, 18), (34, 51)), ((17, 19), (20, 21))],
    6: [((12, 13), (28, 23)), ((0, 1), (28, 32)), ((2, 4), (45, 46)), ((3, 7), (41, 43)), ((5, 9), (42, 44)), ((6, 10), (35, 36)), ((8, 11), (29, 31)), ((14, 16), (61, 62)), ((15, 17), (34, 39)), ((18, 22), (27, 30)), ((19, 20), (26, 33)), ((21, 23), (24, 25))],
    7: [((14, 15), (33, 29)), ((0, 1), (50, 52)), ((2, 5), (39, 40)), ((3, 4), (49, 51)), ((6, 9), (42, 48)), ((7, 8), (30, 37)), ((10, 13), (53, 54)), ((11, 12), (38, 43)), ((16, 20), (36, 41)), ((17, 19), (72, 73)), ((18, 22), (35, 46)), ((21, 25), (31, 33)), ((23, 27), (32, 34)), ((24, 26), (27, 28))],
    8: [((16, 17), (38, 31)), ((0, 1), (58, 60)), ((2, 3), (44, 48)), ((4, 7), (55, 56)), ((5, 6), (59, 61)), ((8, 11), (36, 40)), ((9, 10), (43, 46)), ((12, 15), (50, 62)), ((13, 14), (53, 57)), ((18, 19), (45, 49)), ((20, 22), (83, 84)), ((21, 25), (38, 41)), ((23, 24), (42, 47)), ((26, 28), (33, 37)), ((27, 29), (35, 39)), ((30, 31), (32, 34))],
    9: [((18, 19), (43, 35)), ((0, 1), (66, 68)), ((2, 5), (50, 54)), ((3, 4), (65, 67)), ((6, 7), (60, 62)), ((8, 9), (48, 55)), ((10, 12), (69, 70)), ((11, 15), (46, 53)), ((13, 14), (57, 64)), ((16, 20), (49, 52)), ((17, 21), (43, 51)), ((22, 26), (41, 63)), ((23, 25), (94, 95)), ((24, 27), (45, 47)), ((28, 29), (38, 56)), ((30, 31), (42, 44)), ((32, 34), (39, 40)), ((33, 35), (36, 37))],
    10: [((20, 21), (48, 39)), ((0, 1), (74, 76)), ((2, 5), (60, 62)), ((3, 4), (73, 75)), ((6, 8), (69, 70)), ((7, 9), (51, 54)), ((10, 12), (77, 78)), ((11, 15), (61, 64)), ((13, 16), (67, 72)), ((14, 17), (46, 57)), ((18, 22), (56, 59)), ((19, 23), (58, 71)), ((24, 25), (50, 55)), ((26, 28), (105, 106)), ((27, 30), (47, 63)), ((29, 31), (52, 53)), ((32, 36), (42, 44)), ((33, 35), (48, 49)), ((34, 38), (43, 45)), ((37, 39), (40, 41))],
    11: [((22, 23), (53, 43)), ((0, 1), (82, 84)), ((2, 6), (65, 66)), ((3, 4), (81, 83)), ((5, 7), (76, 77)), ((8, 9), (64, 70)), ((10, 12), (85, 86)), ((11, 13), (78, 79)), ((14, 15), (58, 68)), ((16, 17), (62, 74)), ((18, 20), (52, 69)), ((19, 21), (61, 71)), ((24, 25), (60, 63)), ((26, 30), (59, 67)), ((27, 28), (53, 55)), ((29, 31), (116, 117)), ((32, 33), (56, 80)), ((34, 37), (50, 51)), ((35, 39), (54, 57)), ((36, 40), (46, 48)), ((38, 42), (47, 49)), ((41, 43), (44, 45))],
    12: [((24, 25), (58, 47)), ((0, 1), (90, 92)), ((2, 6), (73, 74)), ((3, 4), (89, 91)), ((5, 7), (84, 85)), ((8, 9), (72, 78)), ((10, 12), (93, 94)), ((11, 13), (86, 87)), ((14, 18), (56, 69)), ((15, 16), (77, 81)), ((17, 19), (71, 75)), ((20, 21), (60, 70)), ((22, 23), (66, 68)), ((26, 30), (67, 83)), ((27, 31), (62, 63)), ((28, 29), (76, 88)), ((32, 34), (127, 128)), ((33, 36), (57, 61)), ((35, 38), (64, 65)), ((37, 41), (54, 55)), ((39, 43), (58, 59)), ((40, 44), (50, 52)), ((42, 46), (51, 53)), ((45, 47), (48, 49))],
}


def construct_4C4(m: int, k: int) -> list[int]:
    """Construct graceful labeling for Ala(m, 4*C_4, k), i.e., parts=[2,2,2,2], m,k>=1."""
    if m < 1 or k < 1:
        raise ValueError("Require positive integers m and k")
    A = [8 * (k + 3 + j) for j in range(m)]
    B = [x for bp, _ in PAIRS_4C4 for x in bp]
    C = [a * k + c for _, cp in PAIRS_4C4 for a, c in cp]
    D = [14 + 8 * l for l in range(k)]
    return A + B + C + D


def construct_even_sC4(w: int, m: int, k: int) -> list[int]:
    """Construct graceful labeling for Ala(m, (2w)*C_4, k) for w in 2..12 and m,k>=1."""
    if w == 2:
        return construct_4C4(m, k)
    if w not in PAIRS_BY_W:
        raise ValueError(f"Unsupported w={w}; expected 2..12")
    if m < 1 or k < 1:
        raise ValueError("Require positive integers m and k")
    n = 4 * w
    d = 2 * n - 2
    A = [n * (k + 3 + j) for j in range(m)]
    B = []
    C = []
    for idx, (bp, (c0, c1)) in enumerate(PAIRS_BY_W[w]):
        B.extend(bp)
        if idx == 0:
            C.extend([c0, n * k + c1])
        else:
            C.extend([n * k + c0, n * k + c1])
    D = [d + n * l for l in range(k)]
    return A + B + C + D


def verify_t2_independent(m: int, k: int, parts: list[int], lab: list[int]) -> tuple[bool, str]:
    """Independent from-scratch verifier for Ala(m, G, k) with G = union of C_{2*r}."""
    if min(m, k) < 1 or any(r < 2 for r in parts):
        return False, "invalid parameters"
    n = sum(parts)
    q = n * (m + k + 2)
    if len(lab) != m + 2 * n + k:
        return False, "wrong label length"
    if len(set(lab)) != len(lab):
        return False, "duplicate vertex label"
    if any(not isinstance(x, int) or x < 0 or x > q for x in lab):
        return False, "label out of [0, q]"
    A = lab[:m]
    B = lab[m : m + n]
    C = lab[m + n : m + 2 * n]
    D = lab[m + 2 * n :]
    diffs: list[int] = []
    for a in A:
        for b in B:
            diffs.append(abs(a - b))
    offset = 0
    for r in parts:
        for i in range(r):
            b_val = B[offset + i]
            diffs.append(abs(b_val - C[offset + i]))
            diffs.append(abs(b_val - C[offset + (i + 1) % r]))
        offset += r
    for d_val in D:
        for c_val in C:
            diffs.append(abs(d_val - c_val))
    if len(diffs) != q:
        return False, "edge count mismatch"
    if sorted(diffs) != list(range(1, q + 1)):
        return False, "edge differences != {1..q}"
    return True, "ok"


def run_suite() -> dict:
    # Read-only cross-check with existing mehrshad2/general_t2.py verifier
    sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "mehrshad2"))
    from general_t2 import verify as upstream_verify  # type: ignore

    checks = 0
    per_w = {}
    m_vals_w2 = list(range(1, 21)) + [97, 999]
    k_vals_w2 = list(range(1, 21)) + [101, 997]
    for m in m_vals_w2:
        for k in k_vals_w2:
            lab = construct_even_sC4(2, m, k)
            ok, msg = verify_t2_independent(m, k, [2, 2, 2, 2], lab)
            assert ok, msg
            assert upstream_verify(m, k, [2, 2, 2, 2], lab)
            checks += 1
    per_w[2] = len(m_vals_w2) * len(k_vals_w2)

    mk_grid = [1, 2, 3, 4, 5, 8, 17, 41, 100]
    for w in range(3, 13):
        parts = [2] * (2 * w)
        cnt = 0
        for m in mk_grid:
            for k in mk_grid:
                lab = construct_even_sC4(w, m, k)
                ok, msg = verify_t2_independent(m, k, parts, lab)
                assert ok, f"w={w} m={m} k={k}: {msg}"
                assert upstream_verify(m, k, parts, lab)
                cnt += 1
                checks += 1
        per_w[w] = cnt

    # Negative mutation tests: ensure verifier rejects broken labelings
    bad_lab_dup = construct_4C4(2, 2)
    bad_lab_dup[0] = bad_lab_dup[1]
    ok_bad1, _ = verify_t2_independent(2, 2, [2, 2, 2, 2], bad_lab_dup)
    assert not ok_bad1 and not upstream_verify(2, 2, [2, 2, 2, 2], bad_lab_dup)

    bad_lab_shift = construct_4C4(2, 2)
    bad_lab_shift[-1] += 1
    ok_bad2, _ = verify_t2_independent(2, 2, [2, 2, 2, 2], bad_lab_shift)
    assert not ok_bad2 and not upstream_verify(2, 2, [2, 2, 2, 2], bad_lab_shift)

    bad_lab_range = construct_4C4(2, 2)
    bad_lab_range[0] += 100
    ok_bad3, _ = verify_t2_independent(2, 2, [2, 2, 2, 2], bad_lab_range)
    assert not ok_bad3 and not upstream_verify(2, 2, [2, 2, 2, 2], bad_lab_range)

    report = {
        "checks": checks,
        "failures": 0,
        "negative_tests_rejected": 3,
        "w_range": "2..12",
        "s_range": [2 * w for w in range(2, 13)],
        "per_w_checks": per_w,
        "example_n8_4C4_m2_k3": construct_4C4(2, 3),
    }
    return report


if __name__ == "__main__":
    summary = run_suite()
    if "--no-save" not in sys.argv:
        res_dir = Path(__file__).resolve().parent / "results"
        res_dir.mkdir(parents=True, exist_ok=True)
        out_path = res_dir / "cycle_even_C4_validation.json"
        out_path.write_text(json.dumps(summary, indent=2), encoding="utf-8")
    print(json.dumps(summary, indent=2))
