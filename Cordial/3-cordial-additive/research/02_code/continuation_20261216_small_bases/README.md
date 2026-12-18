# Completing cyclic cores and repairing fixed-B obstructions - 2026-12-16

The new cyclic theorem proves EVERY n>=1, EVERY degree 1<=t<=n, EVERY nonempty offset set S in Z_n, and ALL positive outer sizes m,k. It requires a cyclic-offset core, not an arbitrary regular core.

For consecutive offsets S={0,...,t-1}, core labels have a closed three-case formula: repeat 012 on both sides when n=0,1 mod3; repeat 120 when n=2 mod3 and t=0,2 mod3; in the remaining case use B=120120... and C=2 followed by 120120... . Outer shifts and tails are the already proved common completion rule.

For arbitrary S, one C cut shift is found by at most n constant-size count updates. The written proof uses a unit-step averaging lemma, not finite extrapolation. No automorphism search or exponential vertex-label search is involved.

```
python solve_core.py input.json 1 1 output.json
python circulant_all_degrees.py input.json 2 3 output.json
```

Input: `{"n":11,"offsets":[0,1,2,3]}`, or zero-based adjacency lists / binary rows. Matrix recognition checks the supplied indexing only; failure does not prove the graph has no cyclic indexing. `solve_core.py` falls back to all preceding proved methods and optional complete finite enumeration (`--unlimited`) for other cores. UNKNOWN is never a negative graph.

`quartic_family.py` gives an explicit quartic family n=3q+1, q>=2. A prescribed balanced B coloring has no completion even at m=k=1, but a different three-periodic B/C coloring works for ALL q and ALL outer sizes. Three phase rows suffice. The complement has degree n-4 and is also covered; `compose` combines original quartic components using the matching-phase rule. The positive formula requires the actual constructed edge pattern, not just the same profile counts.

```
python quartic_family.py --q 4 --m 1 --k 1 --output family13.json
python quartic_family.py --q 4 --complement --m 2 --k 3 --output complement13.json
python quartic_family.py --table
```

The fixed-B obstruction is NOT a noncordial Ala graph. Its parity/moment contradiction is proved for all q; the same graphs have explicit positive formulas. Three small diagnostic inputs were also independently exhausted over all C assignments and received positive nine-base certificates after changing B.

Reproduce with `python validate_circulant.py`, `python validate_periodic.py`, `python validate_probes.py`. The last needs the native diagnostic executables compiled from the corresponding C++ sources. Compile with `g++ -std=c++17 -O2 exploration/profile_probe.cpp -o profile_probe.exe` and similarly for profile_probe_odd / profile_probe_mod2. These diagnostics negate fixed-label premises only.

Dependency: sibling continuation_20261216_unrestricted_outer supplies the common completion and independent verifier; earlier sibling packages supply optional fallback constructors. All new Python construction logic uses standard-library modules. Main published entry point is solve_core.py. The unrestricted theorem for every regular core and every positive outer size is STILL NOT proved: the six small outer families for arbitrary cores remain open.
