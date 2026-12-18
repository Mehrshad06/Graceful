# Reproduce the verified constructions

All constructor outputs marked VERIFIED pass an explicit whole-graph check. UNSUPPORTED is a domain statement about these formulas, not a nongracefulness conclusion.

## Compile from Code/

```
g++ -O2 -std=c++17 src/graceful_catalog.cpp -o build/graceful_catalog.exe
g++ -O2 -std=c++17 src/even_degree_blowup.cpp -o build/even_degree_blowup.exe
g++ -O2 -std=c++17 src/core_templates.cpp -o build/core_templates.exe
```

## Validate and construct

```
build/graceful_catalog.exe --test
build/even_degree_blowup.exe --test
python src/independent_verify.py
python src/verify_blowup.py
build/graceful_catalog.exe --construct 4 5 2,2,3
build/graceful_catalog.exe --construct 7 8 2,3,4
build/graceful_catalog.exe --mix 7 8 '2,3,5;4,6;2,2,2,4'
build/even_degree_blowup.exe --construct 3 4 2,2,2,3,3 3
build/even_degree_blowup.exe --mix 7 8 '2,3,5;4,6;2,2,2,4' 3
```

The CSV argument is the sorted list of cycle half-lengths. Every core component uses b_i adjacent to c_i,c_(i+1 mod r). Map an arbitrary isomorphic core by traversing its cycles first.

Even-n core formulas require an even outer order. Odd-n formulas require an even outer order e>=4 and the other order at least e-1. The prior C6 and 2*C6 formulas retain their larger domains. The common consequence for every 2<=n<=19 is m>=3, k=m+1. Refer to the reports for exact scope and prior results.

Mixed groups must have the same even base n and each must have a verified mode-2 certificate. Any positive number of groups is allowed. Higher-degree expansion requires a checked alpha seed; the code explicitly checks this hypothesis.

## Optional exact discovery

```
build/core_templates.exe 2,2,3 0 5 11
```

Arguments: cycle half-lengths, mode (0/1 for odd n, 2 for even n), time limit in seconds, deterministic branch-order seed. This returns a raw finite candidate certificate. Discovery success is not a new unbounded theorem until the certificate and all hypotheses are checked. The production constructor uses the already verified embedded tables and does not search.

The explicit verifiers cap q at 50 million edges. Resource limits and UNKNOWN search outputs have no mathematical implication. The algebraic proof domains are unbounded in their stated parameters.

## Explicit formula report

Read ../Project.pdf for the actual vertex-label formulas and complete proofs. All fixed coefficients and signed core differences are printed in ../Appendices. Each of the 489 core types has a standalone printable HTML document under ../Cases.

The additional constructions.cpp / constructions.exe implements the n=4w single-cycle and corrected complete-block formulas. Run constructions.exe with no arguments for its tests, or use `constructions.exe n4w 1` and `constructions.exe amir 3 2 1 2`.

From the package root, run `python Verification/verify_printed_formulas.py` to independently check the indexed formulas actually written in the report.
