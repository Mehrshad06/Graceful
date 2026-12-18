# Signed-forest triplet blocks - 2026-12-16

This proves ALL positive outer sizes for EVERY regular core satisfying the stated block criterion, at any degree and size. It does not prove every arbitrary regular core has such a partition. The universal all-core/all-outer theorem remains open.

Partition each side into ordered triples plus n mod 3 singletons. Every 3x3 block must be biregular. Singleton-to-triple connections must be all or none. A degree-1 block is a permutation y=sigma*x+a over F3; degree 2 is its complement. Blocks with sigma=-1 form the defect graph, with weight +1 for degree 1 and -1 for degree 2. Require this graph to be a forest and its signed edge total W to be divisible by 3.

The labels are simply x+u on a B triple and y+v on a C triple. Pair positive/negative defect edges and give both target color 0; assign remaining edges 012 cyclically. On each tree set one root phase to 0, then propagate next_phase=target-a-current_phase modulo 3. Fixed vertices use the tiny proved table; the preceding common completion handles all m,k.

```
python twisted_blocks.py input.json 1 1 output.json
python construct_with_blocks.py input.json 2 3 output.json
python make_examples.py
python make_examples.py --extensions 2
python validate_blocks.py
```

Input: zero-based adjacency lists in `adjacency`. Optional `B_triples`, `C_triples`, `B_fixed`, `C_fixed` give the partition. Defaults are consecutive triples, then the last n mod 3 vertices. Supplying a suitable partition is part of this sufficient criterion; recognition failure in that indexing is UNKNOWN, never NO. No claim is made that searching every partition would cover every graph.

`construct_with_blocks.py` tries the new proof, then all preceding cyclic/periodic/unrestricted-outer methods and optional finite enumeration (`--unlimited`). Every returned witness is independently checked by a full vertex/edge walk. The new recognition and phases take O(n^2+nt) time and current storage; independent full verification takes O(n(m+k+t)). Finding an unknown partition is outside this bound.

`make_examples.py` constructs four n=11 inputs at t=4,5,6,7, with 36 positive base certificates proving all their outer sizes. They also belong to parametrized block families: arbitrary offsets a in each local permutation remain covered by the proof. A negative sign rectangle shows that the prescribed triples cannot all be orbits of a group-preserving order-three automorphism; this does not rule out every other possible automorphism.

The explicit extension adds h six-vertex groups on each side, giving n=11+6h and degrees 4,5,n-5,n-4 for every h>=0. Their local degree matrices are diag(D4, [[2,2],[2,2]], ...) and diag(D5, [[3,2],[2,3]], ...); all new permutations have sigma=+1. W and its forest stay unchanged. This is an infinite construction and proof, not an extrapolation from tested sizes.

All code uses the Python standard library. Shared completion/verifier: sibling `continuation_20261216_unrestricted_outer`. General fallback: sibling `continuation_20261216_small_bases` and its documented predecessors. The graph generator uses a fixed seed; validation reports list scope and counts. Reproduction writes JSON beside these scripts; archived release reports are under 05_validation, witnesses under 03_certificates, and inputs under 04_graphs.
