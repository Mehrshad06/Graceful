# All cores, all degrees, sufficient outer sizes - 2026-12-16

New theorem: for every simple t-regular bipartite core with side size n, every degree 1<=t<=n, and positive m,k >= n*min(t,n-t), the Ala graph is additive 3-cordial. No symmetry or supplied neighborhood coloring is assumed. This is not yet a theorem for all positive m,k.

The direct construction for n>=6, 1<=t<n has the sharper sufficient bound `L=max(ceil(2*n*d/3)+10, ceil(n*d/3)+13)`, d=min(t,n-t). At most two B-label swaps and three C rotations suffice. Outer counts are explicit. The simple n*d bound combines this construction with the previously proved degree classes d<=3. Complete cores and very small cores use prior finite/residue results.

Python standard-library code:

```
python universal_outer.py input.json m k result.json
python construct_any.py input.json m k result.json
python certify_all_outer.py input.json certificate.json
python verify_all_outer.py certificate.json
```

Input JSON contains zero-based `adjacency` (or binary `rows`). `universal_outer.py` is the deterministic new construction and returns UNKNOWN if its signed outer counts are negative outside the sufficient bound. `construct_any.py` also tries earlier proofs and the optional bounded core-criterion search. `certify_all_outer.py` stores nine independently verified witnesses for m,k=1,2,3; these certify ALL positive outer sizes for that ONE finite core. The `lift` function constructs arbitrary requested outer sizes from the certificate.

Complete, potentially exponential fallback:

```
python construct_any.py input.json m k result.json --unlimited
python certify_all_outer.py input.json certificate.json --unlimited
python certify_all_outer.py input.json certificate.json --exact-only --unlimited
```

Only exhausted FULL enumeration can yield a negative result for a finite Ala graph. A failed sufficient criterion is never a graph NO; a budget limit is UNKNOWN. A complete algorithm for each finite core does not prove universal positivity for all cores. For the global theorem the missing small outer families reduce to six unordered pairs, while a fixed core still requires all nine bases.

Optional acceleration: `core_bridge.exe` uses the authoritative earlier C++ search and supports n<=120. Compile this bridge from the published folder with `g++ -std=c++17 -O2 -I .. core_bridge.cpp -o core_bridge.exe`. The existing sibling `continuation_20261115/search_core.hpp` and common headers are required. Earlier known-family fallback imports the sibling `continuation_20261215_general_degree` package, which in turn uses the prior proved-family package. The new large-outer construction itself needs only the local Python files.

Reproduce `python validate_universal.py` and `python validate_all_outer.py`. Results: all 4477 labeled regular cores through n=5 tested at nine bases; 618 switched regular samples up to n=121; 43767 full label walks in the first check; 94 all-outer certificates and 1128 seed/lift walks in the second. The exact fallback and honest UNKNOWN path are exercised. These checks validate the code; the all-n theorem is proved algebraically in the proof folder.
