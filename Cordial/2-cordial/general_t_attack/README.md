# General-degree research: no-gap reduction

Start with [report_fa.md](report_fa.md). The universal conjecture remains open.

Proved here:

- The no-gap subset-sum interval reduction, including all five parity cases.
- The complete two-obstruction classification for every circulant connector.
- A half-sized no-gap set for every fixed quartic bipartite connector, by a complete 23-case Venn table.
- Consequently, cordiality of every Ala graph with connector degree `n-4`.

The classification therefore covers all `n <= 9`. Remaining general positive cases lie in `n >= 10`, `5 <= t <= n-5`, outside the two parity obstructions.

No universal proof of no-gap existence for arbitrary degree is claimed. The stronger quartic assertion for subset size `floor(n/2)-1` is also not claimed. Existing manuscript sources in `revised_paper_v3` are untouched.

All new verification programs use only the Python standard library, or C++20. Reproduction commands and certificate descriptions appear in the report. The finite-case proof is self-contained in [proof_quartic_no_gap_fa.md](proof_quartic_no_gap_fa.md); the complete English reduction and circulant theorem are in [proof_reduction_and_circulant_en.md](proof_reduction_and_circulant_en.md).

The graph samplers are deterministic seeded switch chains, not uniform or pairwise non-isomorphic samples. Random tests are evidence only. JSON certificates intentionally preserve graph rows and witnesses; generated executables, caches and console summaries are ignored.
