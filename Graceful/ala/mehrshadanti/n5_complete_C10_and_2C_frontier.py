"""Complete classification of C_10 (n = 5, parts = [5]) for ALL m, k >= 1,
plus [2, 3] extension to k = 8 (m >= 5) and m = 8 (k >= 5),
and certified connected even cycles C_{2n} for n in {24, 40, 48, 52, 56, 60} (ALL m, k >= 1).
"""

from __future__ import annotations

import json
import sys
from pathlib import Path

from cycle_even_C4_families import verify_t2_independent


def reverse_layers_t2(layers: list[list[int]], parts: list[int]) -> list[list[int]]:
    """Reverse (A, B, C, D) -> (D, C_rev, B_rev, A) preserving disjoint cycle edges."""
    A, B, C, D = layers
    B_rev: list[int] = []
    C_rev: list[int] = []
    off = 0
    for r in parts:
        for i in range(r):
            B_rev.append(C[off + ((-i) % r)])
            C_rev.append(B[off + ((-i) % r)])
        off += r
    return [list(D), B_rev, C_rev, list(A)]


def construct_C10_all_mk(m: int, k: int) -> list[int]:
    """Unconditional closed-form graceful labeling of Ala(m, C_10, k) for EVERY m, k >= 1."""
    if min(m, k) < 1:
        raise ValueError("Require positive integers m and k")
    if m == 1:
        Ak = [5 * (4 + j) for j in range(k)]
        Bk = [0, 1, 2, 3, 4]
        Ck = [8, 6, 12, 17, 16]
        Dk = [15]
        A, B, C, D = reverse_layers_t2([Ak, Bk, Ck, Dk], [5])
        return A + B + C + D
    if m == 2:
        if k == 1:
            return [20, 25, 0, 1, 2, 3, 4, 8, 6, 12, 17, 16, 15]
        A = [5 * k + 20, 5 * k + 19]
        B = [0, 4, 8, 2, 6]
        C = [5 * k + 3, 5 * k + 10, 5, 5 * k + 9, 5 * k + 6]
        D = [1] + [11 + 5 * l for l in range(k - 1)]
        return A + B + C + D
    # m >= 3, ANY k >= 1 (new unconditional closed-form theorem!):
    A = [5 * (k + 5), 5 * (k + 4), 5 * k + 6] + [5 * (k + 5 + j) for j in range(1, m - 2)]
    B = [0, 2, 4, 1, 3]
    C = [5 * k + 14, 5, 8, 5 * k + 13, 5 * k + 16]
    D = [6] + [15 + 5 * l for l in range(k - 1)]
    return A + B + C + D


def construct_23_frontier_8(m: int, k: int) -> list[int]:
    """Graceful labeling of Ala(m, C_4 U C_6, k) for (m >= 5, k = 8) or (m = 8, k >= 5)."""
    if k == 8 and m >= 5:
        A = [5 * (8 + 3 + j) for j in range(m)]
        B = [1, 3, 0, 2, 4]
        C = [51, 50, 43, 27, 35]
        D = [73, 6, 9, 67, 15, 46, 42, 37]
        return A + B + C + D
    if m == 8 and k >= 5:
        A_r = [5 * (8 + 3 + j) for j in range(k)]
        B_r = [1, 3, 0, 2, 4]
        C_r = [51, 50, 43, 27, 35]
        D_r = [73, 6, 9, 67, 15, 46, 42, 37]
        A, B, C, D = reverse_layers_t2([A_r, B_r, C_r, D_r], [2, 3])
        return A + B + C + D
    raise ValueError("Expected (m>=5, k=8) or (m=8, k>=5)")


def expand_connected_cert(cert: dict, m: int, k: int) -> list[int]:
    """Expand a certified m0=1, B_step=1, k_min=1 connected-cycle certificate to arbitrary m, k >= 1."""
    if m < 1 or k < 1:
        raise ValueError("Require m, k >= 1")
    n = sum(cert["parts"])
    d0 = cert["D_affine"][0][1]
    A = [n * (k + 3 + j) for j in range(m)]
    B = list(cert["B_order"])
    C = [slope * k + c for slope, c in cert["C_affine"]]
    D = [d0] + [cert["D_start"] + n * l for l in range(k - 1)]
    return A + B + C + D


def run_suite() -> dict:
    # Read-only cross-check with mehrshad2/general_t2.py and mehrshad2/periodic_prefix.py
    sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "mehrshad2"))
    from general_t2 import verify as upstream_verify  # type: ignore
    from periodic_prefix import certify as upstream_certify  # type: ignore

    checks = 0
    counts = {
        "C10_all_mk": 0,
        "parts_2_3_frontier_8": 0,
        "connected_24_40_48_52_56_60": 0,
    }

    # 1. C_10 complete test across m, k >= 1
    for m in list(range(1, 16)) + [50, 200]:
        for k in list(range(1, 16)) + [50, 200]:
            lab = construct_C10_all_mk(m, k)
            ok, msg = verify_t2_independent(m, k, [5], lab)
            assert ok, f"C10 m={m} k={k}: {msg}"
            assert upstream_verify(m, k, [5], lab)
            counts["C10_all_mk"] += 1
            checks += 1

    # 2. [2, 3] at k = 8 (m >= 5) and m = 8 (k >= 5)
    for x in [5, 6, 7, 8, 9, 15, 50, 200]:
        for m, k in ((x, 8), (8, x)):
            lab = construct_23_frontier_8(m, k)
            ok, msg = verify_t2_independent(m, k, [2, 3], lab)
            assert ok, f"[2,3] m={m} k={k}: {msg}"
            assert upstream_verify(m, k, [2, 3], lab)
            counts["parts_2_3_frontier_8"] += 1
            checks += 1

    # 3. Certified connected even cycles n in {24, 40, 48, 52, 56, 60}
    certs_path = Path(__file__).resolve().parent / "results" / "connected_certs_24_to_60.json"
    certs = json.loads(certs_path.read_text(encoding="utf-8"))
    for key in ["24", "40", "48", "52", "56", "60"]:
        cert = certs[key]
        n = int(key)
        assert upstream_certify(cert)["k_min"] == 1
        for m in [1, 2, 3, 7, 30]:
            for k in [1, 2, 3, 7, 30]:
                lab = expand_connected_cert(cert, m, k)
                ok, msg = verify_t2_independent(m, k, [n], lab)
                assert ok, f"[{n}] m={m} k={k}: {msg}"
                assert upstream_verify(m, k, [n], lab)
                counts["connected_24_40_48_52_56_60"] += 1
                checks += 1

    # Negative mutation tests
    bad_c10 = construct_C10_all_mk(3, 4)
    bad_c10[2] += 1
    assert not verify_t2_independent(3, 4, [5], bad_c10)[0]

    bad_40 = expand_connected_cert(certs["40"], 2, 2)
    bad_40[-1] = bad_40[0]
    assert not verify_t2_independent(2, 2, [40], bad_40)[0]

    report = {
        "checks": checks,
        "failures": 0,
        "negative_tests_rejected": 2,
        "counts_by_family": counts,
        "example_C10_m3_k1": construct_C10_all_mk(3, 1),
        "example_C10_m4_k9": construct_C10_all_mk(4, 9),
    }
    return report


if __name__ == "__main__":
    summary = run_suite()
    if "--no-save" not in sys.argv:
        out_path = Path(__file__).resolve().parent / "results" / "n5_C10_and_connected_validation.json"
        out_path.write_text(json.dumps(summary, indent=2), encoding="utf-8")
    print(json.dumps(summary, indent=2))
