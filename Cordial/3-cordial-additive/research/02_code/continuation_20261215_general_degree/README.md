# General degree methods - 2026-12-15

These are proved structural families and explicit profile sufficient conditions for arbitrary degree. They are NOT a proof that every regular bipartite core works. Known unconditional degree classes remain 1,2,3,n-3,n-2,n-1,n; earlier finite certification through n=10 is unchanged.

New exact constructions:

- `orbit_lift.py`: any part-preserving order-three automorphism, with a verified fixed-subgraph witness. Equal fixed side sizes <=2 are handled automatically by a 54-row finite table. Free orbits get 012. The theorem is valid for any degree and any outer sizes.
- `projective_family.py`: all PG(2,3^a) incidence cores, a>=1; degrees 4,10,28,... and side sizes 13,91,757,... . Pure Python finite fields and an explicit automorphism; no label search.
- `block_partition.py`: three equal unions of core components, or of complement components. The groups need not be isomorphic. The component partition is found by exact DP.
- `general_profiles.py`: both degree residues 3h+1 and 3h+2, with explicit neighborhood and buffer premises; also uniform neighborhoods at degree 3h. A supplied canonical B coloring is required; it is not guaranteed for every graph.
- `symmetric_family.py`: explicit cores of degrees 4,5,n-5,n-4 at n=3q+2, q>=2, for all outer sizes. These are particular infinite families, not every core of those parameters.

The input format is zero-based JSON adjacency lists. Optional `permutation_B`, `permutation_C` describe the automorphism. Optional `B` supplies labels for the profile construction. Optional `fixed_witness` supplies A,B,C,D vectors for fixed vertices (fixed B/C vertices listed in ascending order). Every positive result is independently checked edge by edge. Failed sufficient premises return UNKNOWN, not NO.

```
python projective_family.py --a 2 --output plane91.json
python construct_general.py plane91.json 2 3 labels.json
python symmetric_family.py --q 3 --tier 5 --output core11.json
python construct_general.py core11.json 4 7 labels11.json
```

`general_profiles.py` is an importable module; use `construct_general.py` as its CLI with supplied B labels. 

`construct_general.py` tries the new structural constructions and then the earlier proved-family dispatcher if the sibling continuation_20261215_t4_algorithms package is present. New constructions themselves use only this folder and Python's standard library. The earlier dispatcher needs its bundled C++ bridge for the cycle/dense families. A complete finite exact decision procedure is also included: `python exact_ala.py input.json m k output.json`, without a budget means an unlimited, potentially exponential run. This is not an infinite existence proof.

Reproduce checks:

```
python make_small_table.py
python validate_general.py
python validate_field.py
python symmetric_family.py --test
python projective_family.py --test
```

The first command regenerates the exact 54-row table. Remaining checks write JSON reports beside these scripts; official results are filed separately under research/05_validation/continuation_20261215_general_degree. General profile checks cover 22561 realized inputs and 225610 complete outer walks. Those finite checks validate implementations; the infinite results rest on the written proofs.

