# Simultaneous-swap and congruence research

Start with [the Persian report](report_fa.md) and [the complete small-order proof](proof_small_orders_fa.md).

Proved here: the swap identity, strict-half-degree congruence breaking, correct complementary row transformations, and quintic targets for every fixed connector at n=10 and n=11. Combined with earlier results, all Ala graphs with n≤11 are classified. General degree five, complementary five and the unrestricted conjecture remain open.

No positive-distance local trap was found on the bounded test collection. The 157 exhaustive state tests enumerate all S,T for the specified graphs; they do not enumerate all regular graphs. The 56 synthesis timeouts are unknown outcomes, not negative certificates. Numeric vector obstructions are explicitly distinguished from realizable global graph minimizers.

Recorded graph rows and certificates are intentional research outputs. Random samples are seeded switch chains, not uniform or pairwise non-isomorphic. All new code is in this folder; imports reuse unchanged prior research. Standard Python/C++20 suffices except for the optional MILP search, which requires NumPy and SciPy. Full reproduction commands are in the report. Executables, caches and console progress are ignored. The v4 manuscript is untouched.
