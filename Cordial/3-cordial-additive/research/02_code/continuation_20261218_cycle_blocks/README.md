# Cycle-compatible triplet blocks - 2026-12-18

The signed-forest theorem is extended to a cactus defect graph: every edge lies in at most one simple cycle, every cycle has length divisible by 6 and one weight sign, and the total signed weight W is divisible by 3. Different cycles may have different signs and may share a vertex. The regular triplet-block and all-or-none singleton assumptions remain required. This is not a theorem for every arbitrary regular core.

Labels remain x+u on each ordered B triple and y+v on each C triple. For a cycle, choose target colors 001122 repeated. Its alternating sum is zero. If a different gain residue is needed, swap zero-based positions 1 and 2; this changes the alternating sum to 1. Multiply colors by the required residue, preserving their counts. Delete one edge per cycle, propagate phases on the remaining forest, and restore the edges: the alternating-sum identities guarantee consistency. The preceding common residue completion gives all positive m,k.

```
python cycle_blocks.py input.json 1 1 output.json
python construct_with_cycles.py input.json 2 3 output.json
python make_cycle_examples.py
python make_cycle_examples.py --extensions 2
python validate_cycles.py
python phase_obstruction.py
```

Input and partition format is the same as the preceding triplet-block release: zero-based `adjacency`; optional ordered `B_triples`, `C_triples`, `B_fixed`, `C_fixed`; consecutive triples and trailing n mod 3 singletons are the default. Recognition is for that supplied partition. Failure returns UNKNOWN, never NO. `construct_with_cycles.py` then falls back to all preceding methods; `--unlimited` requests complete finite enumeration for one input where needed, not a proof for all regular graphs.

`make_cycle_examples.py` creates new n=11 degree-4,5,6,7 inputs with a genuine defect C6. All are rejected by the previous forest criterion in the supplied partition, but this theorem proves all positive outer sizes. Internal gains are arbitrary. Extensions yield n=11+6h and degrees4,5,n-5,n-4 for every h>=0. `degree_family(t)` gives n=3t, degree t for every t>=3, also covered along with its degree-2t complement.

`phase_obstruction.py` proves/checks failure of a more general mixed-sign cycle in one fixed positive-slope phase scheme. All 6561 phase choices fail in that ordered partition, yet reversing three local B orders gives a positive nine-base certificate for the very same graph. This is not a negative Ala graph and does not show failure of all periodic triple orderings.

All mathematical code is Python standard library. Shared block partitions and fallback constructors come from sibling `continuation_20261216_twisted_blocks`; common completion/verifier from sibling `continuation_20261216_unrestricted_outer`. The full transitive dependency chain is documented in those releases. Construction with a supplied partition is O(n^2+nt) in current time/storage; full independent verification is O(n(m+k+t)). Finding an unknown partition is outside that bound. The exact actual adjacency matrix and every output witness are verified.

The general all-regular-core/all-positive-outer theorem is still unproved. Remaining gaps include arbitrary partitions, mixed-sign cycles, and overlapping cycles outside the new criterion. Do not quote the family examples as solving every degree-4 or degree-5 regular core.
