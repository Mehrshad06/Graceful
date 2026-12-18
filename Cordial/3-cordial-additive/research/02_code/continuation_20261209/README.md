# Additive Z3 research continuation — 2026-12-09

## Proven results

- Every Ala graph with `n <= 10`, every positive regular degree `t <= n`, and every positive outer pair `m,k` is additive 3-cordial. The new exhaustive cases are `n=10,t=4,5,6`.
- New analytic formula for **every** degree and **every** core with `n=2t, m=t+3u, k=t+3w` (`u,w >= 0`).
- A more general analytic sufficient theorem covers outer sizes `m,k >= max(t,n-t)` with the explicitly stated residue conditions. See `PROOF_universal_outer_fa.md` in the corresponding proofs folder.
- No proved non-additive-3-cordial Ala graph was found. This does not prove the unrestricted theorem for all core sizes.

## Folder locations

This folder belongs in `research/02_code/continuation_20261209`.

- Proofs: `../../01_proofs/continuation_20261209`
- Compressed witnesses: `../../03_certificates/continuation_20261209`
- Complete graph lists and samples: `../../04_graphs/continuation_20261209`
- Machine-readable validation: `../../05_validation/continuation_20261209`

## Build and verify

Run PowerShell from this code folder:

```powershell
.\build.ps1
.\universal_outer.exe --show 10 5 5 5
.\universal_outer.exe --test 50
.\exact_ala.exe --selftest
python .\verify_all.py
```

`verify_all.py` uses Python's standard library only. It extracts each compressed witness into a temporary folder inside the validation folder, checks ordered coverage of every source graph, and removes the temporary file afterward. It also checks the expected number of core witnesses and all nine outer bases per core.

## Reproduce complete enumeration and certification

Build the bundled official nauty source using `build_nauty.ps1`; gcc, g++, tar and PowerShell are required. No download is required: the unmodified source archive and license are in `third_party`.

```powershell
.\build_nauty.ps1
.\genbg.exe -d4 -D4 10 10 n10_t4.g6
.\genbg.exe -d5 -D5 10 10 n10_t5.g6
.\certify_g6.exe n10_t4.g6 10 n10_t4.tsv 1000000 n10_t4_search.json n10_t6.tsv
.\certify_g6.exe n10_t5.g6 10 n10_t5.tsv 1000000 n10_t5_search.json
```

The last two calls write **compact core witnesses**, not the old 12-column full-Ala certificate format. Use `verify_witnesses.exe`, not the old `verify_sum_certificates.exe`, to check these files. The independent checker constructs and walks all nine outer bases itself.

`certify_g6` argument `side=0` accepts whitespace-separated binary matrix rows, one graph per line, up to the inherited search limit `n=120`. Its complement fallback is valid only for core remainders 0 or 1, and each converted witness is checked on the actual original graph. It never reports a whole graph as noncordial when a sufficient criterion is absent.

## Exact negative decision

```powershell
.\exact_ala.exe example_matrix.txt 1 1 10000000
```

The file's first line is one complete core matrix, with rows separated by spaces. This solver assigns labels to the **whole** Ala graph without requiring balanced `B,C` separately. `YES` gives a checked witness, `UNKNOWN` means the node budget was exhausted, and `NO` is reserved for exhaustive failure of the entire allowed labeling space. No `NO` Ala instance was produced in this continuation. Its worst-case time is exponential.

## Counts and scope

| Degree at n=10 | All side-preserving classes | Independently walked outer bases |
|---|---:|---:|
| 4 | 121790 | 1096110 |
| 5 | 601055 | 5409495 |
| 6 | 121790 | 1096110 |

The separate 1320 larger samples are **not** exhaustive or uniformly distributed. Each has a valid core witness and all nine outer bases were independently checked. One sample initially exceeded a 1,000,000-node budget; a larger budget found a positive witness at 1,594,475 nodes. A timeout is not a negative result.

nauty/Traces reference: McKay and Piperno, Practical Graph Isomorphism, II, Journal of Symbolic Computation 60 (2014), 94–112. https://doi.org/10.1016/j.jsc.2013.09.003

Official source: https://pallini.di.uniroma1.it/nauty2_9_3.tar.gz
