# Connected-graph additive 3-cordial conjecture

Local research date: 2026-12-11. This is Hovey's conjecture for finite simple connected undirected graphs, not a proven general theorem. See the Persian report and Gallian's 27th edition, actual PDF page 100.

Every connected graph on 1 through 10 vertices was generated up to isomorphism with nauty 2.9.3 `geng -c N output.g6`. All 11,989,764 graphs have a valid witness. The independent verifier checks connectivity and every vertex/edge count. This proves the finite range, subject to the standard enumerator's coverage; it does not prove the infinite conjecture.

Folders: `reports`, `code`, `data`, `validation`, `tools`. All folder names are English. The original article is preserved in its original folder; only summaries and an extracted-text cache are added there.

## Reproduce and verify

Use Python 3 and a C++17 compiler. The supplied `geng.exe` is a native Windows build; the original nauty archive is provided for other platforms. Tool provenance is in `validation/manifest.json`.

```
g++ -O3 -std=c++17 code/connected_check.cpp -o connected_check.exe
g++ -O3 -std=c++17 code/connected_verify.cpp -o connected_verify.exe
connected_check.exe --selftest
python code/reproduce.py --verify-exe connected_verify.exe
```

`reproduce.py` checks all compressed/uncompressed SHA-256 hashes, extracts pairs into a temporary directory and independently verifies them. Add `--geng tools/geng.exe --solver connected_check.exe` to regenerate each graph list and independently check the newly searched witnesses; generation order may differ across tool versions, so new witnesses are verified against their own lists, not paired with old data.

Data scheme: `connected_nN.g6.gz` is headerless short graph6. `connected_nN.labels16le.bin.gz` contains exactly two bytes for each graph in that order, little-endian encoding of `sum(f(v_i)*3**i)`. Decode repeated remainders mod3 in vertex index order 0..N-1. n<=10 ensures no overflow. A pair is inseparable: do not reorder one file alone. Manifest hashes guard against accidental mixing.

The solver normalizes global affine color permutations, prunes only necessary count bounds and has no node/time budget. A negative exit would report complete search failure, but no such case occurred. It was compared against all unnormalized ternary assignments for all 1099 labeled simple graphs of order <=5.

Reference: B.D. McKay and A. Piperno, Practical Graph Isomorphism, II, J. Symbolic Computation 60 (2014) 94–112, DOI 10.1016/j.jsc.2013.09.003. Official tools: https://pallini.di.uniroma1.it/
