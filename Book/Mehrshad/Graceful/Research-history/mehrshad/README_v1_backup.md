# mehrshad — graceful labeling of the crown-core Ala graph

Tools and results for deciding whether the `n`-regular graph

```
        A            (top apex,  degree n)
   u_0 … u_{n-1}      (B-layer)
   v_0 … v_{n-1}      (C-layer)
        B            (bottom apex, degree n)

edges:  A–u_i (all i),  B–v_j (all j),  u_i–v_j for i≠j   (crown = K_{n,n} − perfect matching)
|V| = 2n+2,   m = |E| = n²+n
```

is **graceful** (vertex labels `0..m` injective, edge differences exactly `{1..m}`).

👉 **Read [`ANALYSIS.md`](ANALYSIS.md) for the mathematics** (proofs, the important
correction about the Kaheni paper, the obstruction, and the conjecture).

## TL;DR results

* **`n ≡ 2 (mod 4)` → NOT graceful.**  Full proof (Rosa's parity), see ANALYSIS §3.1.
* **`n = 3, 4, 5` → graceful**, with exactly **54 / 138 / 114** labelings (canonical form
  `A=0, u_0=m, v_1<…<v_{n-1}`). All listed in [`output/`](output).
* **`n ≥ 7` (e.g. `n=7`, odd, outside Rosa) → OPEN.** Conjecture: graceful **iff**
  `n ≢ 2 (mod 4)`.

## Programs

| file | what it does | build |
|------|--------------|-------|
| `../../solvers/enumerate_all.cpp` | enumerates **all** graceful labelings (canonical form); reproduces 54/138/114; `--first` finds one. Fast bitmask DFS, needs `m≤63` (n≤7). | `g++ -O3 -std=c++20 -static enumerate_all.cpp -o enumerate_all` |
| `../../solvers/solve_one.cpp` | finds **one** labeling by exact MRV backtracking (general n; bitset). | `g++ -O3 -std=c++20 -static solve_one.cpp -o solve_one` |
| `../../solvers/anneal2.cpp` / `anneal3.cpp` | fast randomized (WalkSAT-style) search; finds a labeling quickly when one is "easy", cannot prove non-existence. | `g++ -O3 -std=c++20 -static anneal2.cpp -o anneal2` |
| `../../solvers/construct_search.cpp` | searches the clean AP/tiling family; **proves the residue obstruction** (no member exists) — see ANALYSIS §4. | `g++ -O3 -std=c++20 -static construct_search.cpp -o construct_search` |
| `../../solvers/solve_topu.cpp` | searches the "top-block `u`" family (`A=0`, `u`={n²+1..n²+n}, optional widening window); gives clean explicit labelings for n=3,4,5. Run: `./solve_topu <n> [window]`. | `g++ -O3 -std=c++20 -static solve_topu.cpp -o solve_topu` |
| `../../solvers/solve_vfixed.cpp` | reduced search with the ansatz `v_j=j` (only n+2 vertices searched). | `g++ -O3 -std=c++20 -static solve_vfixed.cpp -o solve_vfixed` |
| `verify_outputs.py` | independently re-verifies every labeling in `output/`. Run: `python verify_outputs.py 3 4 5`. | — |

> On MSYS2/Windows use `-static` (otherwise the exe needs the ucrt64 runtime DLLs on PATH).

## Run

```bash
./enumerate_all 3            # writes output/3.txt and prints "54 graceful labelings"
./enumerate_all 5 --quiet    # just the count (no file)
./enumerate_all 7 --first    # try to find one labeling for n=7
./solve_one 5                # one exact labeling for n=5
./anneal3 5 1 30             # randomized: n=5, seed=1, 30s budget
./construct_search 7         # shows the structured family is empty (obstruction)
```

Every solver **independently verifies** any labeling it reports (differences `= {1..m}`,
labels distinct).

## Reproducing the headline counts

```bash
for n in 3 4 5; do ./enumerate_all $n --quiet; done
# n = 3 :  54 graceful labelings
# n = 4 :  138 graceful labelings
# n = 5 :  114 graceful labelings
```

`output/{3,4,5}.txt` contain the full lists (each block is `A`, the `u` row, the `v` row,
`B`).


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
