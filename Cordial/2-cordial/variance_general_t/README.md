# Variance and potential research

Read [report_fa.md](report_fa.md) for the complete Persian account.

The general conjecture, including universal degree five and complementary five, remains open. Global potential minimizers can fail the required cardinality-constrained subset sum. Every observed failure was repaired by an equal-potential single swap; this is evidence, not a general theorem.

A complete short analytic proof replaces the 23-case quartic classification proof. It uses a corrected parity-dependent variance bound, an elementary zero-block selection lemma, and at most one controlled swap. It proves the required half-sized edge target directly, rather than a no-gap assertion.

- [One-page proof PDF](short_quartic_proof.pdf)
- [Proof source](short_quartic_proof.tex)
- `conditional_quartic.py` gives a polynomial conditional-expectation construction without a global-minimization oracle.
- `engine.cpp` exhaustively evaluates global minima; `experiments.py` never substitutes local minima.
- All random samples use documented seeds. They are neither uniform nor certified pairwise non-isomorphic.
- Graph rows, exact counts, obstructions and repair certificates are saved in the JSON/CSV files.

Reproduction instructions and dependencies on the prior recorded research are listed in the Persian report. Existing manuscript sources are untouched. Final PDF/JSON/CSV are intentional deliverables; executables, previews, logs and caches are ignored.
