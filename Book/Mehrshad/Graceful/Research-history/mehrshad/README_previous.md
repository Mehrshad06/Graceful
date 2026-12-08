# mehrshad — graceful labeling of the crown-core Ala graph

The graph studied in this repository,

```
        A            (top apex,  degree n)
   u_0 … u_{n-1}      (B-layer)
   v_0 … v_{n-1}      (C-layer)
        B            (bottom apex, degree n)

edges:  A–u_i (all i),  B–v_j (all j),  u_i–v_j for i≠j
|V| = 2n+2,   m = |E| = n²+n,   n-regular
```

**is exactly the crown graph** `Cr(N) = K_{N,N} − I` (complete bipartite minus a perfect
matching) **with `N = n+1`** — see [`documents/research-notes/ANALYSIS.md`](documents/research-notes/ANALYSIS.md) §1. Everything here is
built on that identification: it makes the true symmetry group visible
(`S_{n+1} × Z_2`, twice as large as previously recorded) and makes the search two orders
of magnitude faster.

👉 **Read [`documents/research-notes/ANALYSIS.md`](documents/research-notes/ANALYSIS.md) for the mathematics** — proofs, the corrected
conjecture, and the open problems.
👉 **Read [`documents/research-notes/CONJECTURES.md`](documents/research-notes/CONJECTURES.md)** for the measured hit-rate of every candidate
pattern, and for why those patterns do *not* speed the search up.

## TL;DR results

| n | N = n+1 | m | # graceful labelings | status |
|---|---------|---|----------------------|--------|
| 2 | 3 | 6 | **0** | not graceful (Rosa + exhaustive) |
| 3 | 4 | 12 | **54** | graceful |
| 4 | 5 | 20 | **138** | graceful |
| 5 | 6 | 30 | **114** | graceful |
| 6 | 7 | 42 | **0** | not graceful (Rosa + exhaustive) |
| 7 | 8 | 56 | **2** | graceful (the two are complements of each other) |
| 8 | 9 | 72 | **2** | graceful |
| 9 | 10 | 90 | **0** | **not graceful — new, and NOT explained by Rosa** |
| 10 | 11 | 110 | 0 | not graceful (Rosa) |

* **Proved:** `n ≡ 2 (mod 4)` ⇒ not graceful (Rosa parity).
* **Proved:** for `N ≥ 5` no colour class can be `N` consecutive integers — so the
  interval-tiling constructions of the Alaeiyan–Kaheni paper cannot be adapted here.
* **Disproved:** the old conjecture "graceful ⟺ `n ≢ 2 (mod 4)`" — `n = 9` is a
  counterexample, found by exhaustive search.
* **New conjecture:** graceful exactly for `n ∈ {3,4,5,7,8}`.

All labelings live in [`out/`](out) (one representative per symmetry orbit) and
[`results.json`](results.json); `verify_all.py` re-checks every one of them.

## Programs

| file | what it does |
|------|--------------|
| **`solvers/crown_wave.cpp`** | **the main solver.** Outside-in "wavefront" search over the label line: decide the labels of `[0,t]` and `[m−t,m]`, which pins every difference `≥ m−t` and prunes extremely hard. Finds one labeling, counts all of them, writes solution files, and splits across cores. |
| `solvers/crown_enum.cpp` | independent vertex-by-vertex enumerator in the canonical form. Slower; kept as a cross-check (its output files are identical to `crown_wave`'s). |
| `solvers/crown_sumset.cpp` | exhaustive search of the *separated* (α-like) family via the additive reformulation `{a_i+b_j : i≠j} = {0,…,m−1}` (ANALYSIS §5). |
| `solvers/crown_topblock.cpp` | exhaustive search of the "top block of `N−1` consecutive labels + one outlier" family (ANALYSIS §6.3). |
| `solvers/crown_sep.cpp` | earlier index-based version of the separated search; superseded by `solvers/crown_sumset.cpp`. |
| `solvers/crown_find.cpp` | randomised-restart backtracking over vertices; superseded by `solvers/crown_wave.cpp`. |
| `conjectures.py` | tests a battery of candidate conjectures against all 310 known labelings and prints the percentage that satisfies each — see [`documents/research-notes/CONJECTURES.md`](documents/research-notes/CONJECTURES.md). |
| `mine.py` | Aut-invariant structural statistics (parity split, label frequencies, sum identity). |
| `analyse.py` | structure mining of `out/*.txt`: interleaving depth, longest consecutive run, verification. |
| `verify_all.py` | **independent** verifier — re-checks the graph identity and every labeling in `out/`, `found/` and `results.json` from scratch. |
| `portfolio.sh`, `run_n9.sh` | drive parallel runs of `crown_wave`. |

Build (MSYS2 / ucrt64 — `-static` avoids needing the runtime DLLs on PATH):

```bash
g++ -O3 -march=native -std=c++20 -static crown_wave.cpp -o crown_wave
```

## Run

```bash
./crown_wave 8                        # find ONE labeling for n = 8 (verified on the spot)
./crown_wave 7 --countall             # count every labeling: prints 2
./crown_wave 5 --out out              # write out/5.txt (all 114, canonical form)
./crown_wave 6 --all --nosym          # exhaustive listing, no complementation symmetry break
./crown_sumset 7 --all                # separated family for n = 7: proves it is empty
./crown_topblock 9                    # top-block family for n = 9: proves it is empty
python verify_all.py                  # re-verify everything in this folder
python analyse.py 3 4 5               # structural histograms
```

### Parallel exhaustive runs

`--split D R M` explores only the sub-trees whose index at depth `D` is `≡ R (mod M)`, so
`M` processes together cover the whole tree exactly once:

```bash
./run_n9.sh 9 26 6      # n = 9, 26 workers, split depth 6  (this is how the 0 was proved)
```

The splitting is validated by re-summing a known case:
`Σ_{R<4} crown_wave 5 --countall --split 4 R 4  =  114`.

## Options of `crown_wave`

| flag | meaning |
|------|---------|
| `--countall` | count every graceful labeling (implies exhaustive, no symmetry break) |
| `--all` | list every labeling found |
| `--count K` | stop after `K` labelings |
| `--out DIR` | write `DIR/<n>.txt` in the canonical `A / u / v / B` format |
| `--nosym` | disable the complementation symmetry break (needed for exact counting) |
| `--order uxy` | branch order for the two frontier labels (`u` = unused, `x`/`y` = class) |
| `--rand S`, `--bias B`, `--budget N` | randomised restarts |
| `--split D R M` | work splitting for parallel runs |
| `--cross D` | HEURISTIC: at most `D` labels on the wrong side of `m/2` (encodes "interleaving depth ≤ D"). Makes the search incomplete — a result of 0 proves nothing. |
| `--mid K` | HEURISTIC: at most `K` used labels inside the middle half. Also makes the search incomplete. |
| `--time SEC` | wall-clock limit |

## A note on `found/`

`found/n7.txt` and `found/n8.json` (earlier results, in the circulant convention) are
re-verified by `verify_all.py`. The `n = 7` labeling there turns out to be — up to the
symmetry group and complementation — the **unique** graceful labeling of `Cr(8)`.

Older versions of this file and of `documents/research-notes/ANALYSIS.md` are kept as `documents/research-notes/README_v1_backup.md` and
`documents/research-notes/ANALYSIS_v1_backup.md`.

## Other directories in `mehrshad/`

* [`output/`](output) — outputs (`3.txt`, `4.txt`, `5.txt`) from `solvers/enumerate_all.cpp`, verified by `verify_outputs.py` and inspected by `scan.py`.
* [`logs/`](logs) — parallel exhaustive worker logs (`n8_exhaustive_22workers.log`, `n9_exhaustive_26workers.log`, `r9_workers/`, `sweep.log`, `wf_multi.log`).
* [`Graceful_Ala/`](Graceful_Ala) — follow-up research proving gracefulness for general Ala graphs `Ala(m, G, k)` with `t = 1` and circulant `t ≥ 2` (`T`, `R`, `S` families).
