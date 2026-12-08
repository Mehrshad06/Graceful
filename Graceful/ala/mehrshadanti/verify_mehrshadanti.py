"""Master verification suite for all theorems and constructions in mehrshadanti."""

from __future__ import annotations

import json
from pathlib import Path

import circulant_even_families
import cycle_even_C4_families
import kaheni_extensions_and_complete_blocks
import n5_complete_C10_and_2C_frontier
import noncirculant_and_r12_families


def is_euler_rosa_obstructed(m: int, n: int, t: int, k: int) -> bool:
    """Return True iff Ala(m, G, k) is unconditionally non-graceful by Euler-Rosa parity."""
    q = n * (m + t + k)
    all_even_deg = (n % 2 == 0) and ((m + t) % 2 == 0) and ((t + k) % 2 == 0)
    return all_even_deg and (q % 4 == 2)


def main() -> None:
    root = Path(__file__).resolve().parent
    suites = [
        ("cycle_even_C4_validation.json", cycle_even_C4_families.run_suite()),
        ("circulant_even_validation.json", circulant_even_families.run_suite()),
        ("n5_C10_and_connected_validation.json", n5_complete_C10_and_2C_frontier.run_suite()),
        ("noncirculant_and_r12_validation.json", noncirculant_and_r12_families.run_suite()),
        ("kaheni_extensions_validation.json", kaheni_extensions_and_complete_blocks.run_suite()),
    ]

    # Check consistency with saved JSON artifacts (round-tripped through JSON for string keys)
    for filename, report in suites:
        saved = json.loads((root / "results" / filename).read_text(encoding="utf-8"))
        assert json.loads(json.dumps(report)) == saved, f"{filename} does not match live suite output"

    # Spot-check Euler-Rosa parity predicate across small boundary cases
    assert is_euler_rosa_obstructed(1, 2, 1, 1)    # t=1, n=2 (m=k=1) -> non-graceful
    assert is_euler_rosa_obstructed(3, 6, 3, 1)    # t=3, n=6 (m=3, k=1) -> non-graceful (q=42)
    assert is_euler_rosa_obstructed(1, 6, 5, 1)    # Cr(7) = Ala(1, K_{6,6}-I, 1) -> q=42, non-graceful
    assert not is_euler_rosa_obstructed(2, 6, 2, 2)  # even t -> 4 | q
    assert not is_euler_rosa_obstructed(1, 4, 3, 1)  # n=4 -> 4 | q

    total_pos = sum(r["checks"] for _, r in suites)
    total_neg = sum(r["negative_tests_rejected"] for _, r in suites)
    print(f"ALL MEHRSHADANTI CHECKS PASSED: {total_pos} positive + {total_neg} negative + 5 Euler-Rosa parity checks (0 failures).")


if __name__ == "__main__":
    main()
