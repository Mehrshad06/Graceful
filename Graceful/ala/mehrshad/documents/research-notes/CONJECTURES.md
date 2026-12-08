# Conjecture testing — what holds, in what fraction of the solutions

Tested against **every graceful labeling we know**: all 54 (n=3), 138 (n=4), 114 (n=5),
2 (n=7) and 2 (n=8) — **310 labelings in total**, i.e. the complete solution sets.

Reproduce with `python conjectures.py 3 4 5 7 8`.

## How to read the two columns

`Aut(G_n) = S_{n+1} × Z_2` **moves the apex pair**: any of the `n+1` matched index pairs
may play the role of `(A,B)`, and the two classes may be swapped. So a statement about
"the u row" or "the vertex d = B" is *not* a property of the labeling — it is a property of
one of `2(n+1)` equivalent ways of naming it. Hence:

* **CANON** — holds for the canonical representative `A = 0, u_0 = m, v_1 < … < v_{n-1}`
  (this is what `out/*.txt` stores, and what your own measurement was made on).
* **EXISTS** — holds for at least one of the `2(n+1)` namings of the same labeling.

## Results

| conjecture | n=3 | n=4 | n=5 | n=7 | n=8 | verdict |
|---|---|---|---|---|---|---|
| **U1  sum(u) > d** | 100% | 100% | 100% | 100% | 100% | **trivial** — see below |
| **U2  sum(u) > d + sum(v)** | 98.15% | 100% | 100% | 100% | 100% | 309/310 — one counterexample at n=3 |
| **U3  min(u) > min(v)** | 94.44% | **94.93%** | 94.74% | 100% | 100% | ≈95%, heuristic only |
| C1  sum(u) > sum(v) | 100% | 100% | 100% | 100% | 100% | 310/310 |
| C2  sum(u) > 2·sum(v) | 77.78% | 76.09% | 75.44% | 100% | 100% | ≈76% |
| C3  max(u) > max(v) | 100% | 100% | 100% | 100% | 100% | **trivial** |
| C4  min(u) > max(v)  (separated) | 44.44% | 15.22% | 23.68% | 0% | 50% | fails |
| C5  d > A | 100% | 100% | 100% | 100% | 100% | **trivial** |
| C6  d > m/2 | 74.07% | 70.29% | 66.67% | 50% | 100% | ≈70% |
| E2  min(u) ≤ n | 16.67% | 22.46% | 19.30% | 50% | 0% | fails |
| E3  min(v) ≤ n | 100% | 100% | 100% | 100% | 100% | 310/310 |
| E4  max(u) ≥ m−n | 100% | 100% | 100% | 100% | 100% | **trivial** |
| P1  #even(u) ≥ #even(v) | 75.93% | 75.36% | 71.93% | 50% | 100% | ≈75% |
| P2  one class entirely even | 29.63% | 0% | 21.05% | 100% | 0% | fails |
| P3  A, d opposite parity | 59.26% | 60.87% | 43.86% | 0% | 50% | fails |

**Aut-invariant properties** (no naming choice involved — these are properties of the
labeling itself):

| property | n=3 | n=4 | n=5 | n=7 | n=8 | verdict |
|---|---|---|---|---|---|---|
| **I2  interleaving depth ≤ 2** | 100% | 100% | 100% | 100% | 100% | **310/310** |
| **I3  ≤ n+1 labels in the middle half** | 100% | 100% | 100% | 100% | 100% | **310/310** |
| I1  interleaving depth ≤ 1 | 96.30% | 75.36% | 61.40% | 0% | 100% | fails at n=7 |
| I4  a class has a run of n consecutive | 25.93% | 8.70% | 0.88% | 0% | 100% | fails |
| I5  labels 0 and 1 both used | 68.52% | 64.49% | 58.77% | 50% | 50% | fails |

*(interleaving depth = the minimum, over all thresholds τ and both orientations, of
(#labels of the low class above τ) + (#labels of the high class at or below τ);
depth 0 = the two classes are completely separated.)*

## Which of these are real, and which are artefacts

**Trivial ones.** In the canonical form `A = 0` and `u_0 = m`. Therefore

* `sum(u) ≥ u_0 = m ≥ d`, and `d ≠ m`, so **U1 `sum(u) > d` is automatic**;
* `max(u) = m ≥ max(v)` — **C3 automatic**;
* `d > A = 0` — **C5 automatic**;
* `max(u) = m ≥ m−n` — **E4 automatic**.

They hold in 100% of solutions because the canonical form makes them true, not because the
graph forces anything. That is also why their EXISTS column is 100%: for *any* labeling you
can always rename it so that they hold.

**Genuinely informative and 100%:** `C1` (sum(u) > sum(v)), `E3` (min(v) ≤ n), and above
all the two Aut-invariant ones **I2** and **I3**. These are the real candidate theorems.

**Your `min(u) > min(v)`** comes out at exactly **94.93%** for n = 4 — the number you
measured. It is a genuine ≈95% regularity, not a theorem: 7 of the 138 labelings at n = 4
violate it. So it can be used as a heuristic filter, never as a proof step.

**Note on EXISTS = 100%.** Almost every row has EXISTS = 100%. That is expected and it
means these statements carry *no* information about the labeling — you can always rename an
arbitrary labeling to satisfy them. Only the CANON column, and the Aut-invariant table,
say anything.

## Do these conjectures actually speed up the search? — measured, and the answer is *no*

This was the point of the exercise, so it was measured directly on n = 7 (where the truth,
exactly 2 labelings, is known). Two heuristic restrictions were added to `crown_wave`:

* `--cross D` : at most `D` labels on the "wrong" side of `m/2` — this encodes I2;
* `--mid  K` : at most `K` used labels inside the middle half — this encodes I3.

| restriction | nodes | time | labelings found |
|-------------|-------|------|-----------------|
| none | 624 421 678 | 25.9 s | 2 ✓ |
| `--cross 4` | 622 744 938 | 25.8 s | 2 ✓ |
| `--cross 3` | 595 555 672 | 23.5 s | 2 ✓ |
| `--cross 2` | 451 559 272 | 17.4 s | **0 — solutions lost** |
| `--mid 6` | 623 701 604 | 25.7 s | 2 ✓ |
| `--mid 5` | 615 132 980 | 25.5 s | 2 ✓ |
| `--mid 4` | 571 613 100 | 24.5 s | **0 — solutions lost** |

So the strongest settings that still keep the solutions buy **less than 5%**. Pushing
further starts destroying solutions before it buys a factor of 2.

**Why.** Profiling the search by wavefront level (`t` = how far the two frontiers have
moved inward) shows where the work is:

```
t=10   0.1%      t=17   3.5%      t=23  10.0%   <- peak
t=13   0.7%      t=19   6.0%      t=25   9.0%
t=15   1.6%      t=21   8.8%      t=28   6.3%
```

The tree explodes in the **middle** of the label range, and the branching there is over
*which labels are used at all*, not over which class they get. All of the conjectures above
constrain the **class assignment** (u versus v) or the position of a handful of labels —
they say almost nothing about the used/unused pattern, which is where the combinatorics
actually lives. That is the honest reason they do not pay off.

## What *did* give orders of magnitude

The one reformulation that produced a huge speedup is the **additive one** for separated
labelings (ANALYSIS §5): writing `a_i = x_i-(c+1)`, `b_j = c-y_j` turns gracefulness into

```
{ a_i + b_j : i ≠ j } = {0, 1, …, m-1}
```

which `../../solvers/crown_sumset.cpp` searches with a "smallest uncovered sum" rule. For n = 9 it
exhausts the separated family in **24 seconds**, against about an hour on 26 cores for the
full search. The catch is that separated labelings only exist for odd n, and the n = 7
solutions have depth 2, so this family is not the whole story.

**The concrete next step** (not implemented here) is to extend that additive machinery from
depth 0 to depth ≤ 2, which conjecture I2 says is all that is needed. The obstacle is that
one "outlier" label contributes `n+1` differences that are *decreasing* in the label value,
which breaks the monotone frontier rule; handling it needs the outlier and the threshold
`c = max X` to be fixed in an outer loop.

A second, smaller and safe win is **chain compression**: the measured branching factor in
the middle levels is ≈ 1.0–1.25, meaning most nodes have a single child (both frontier
labels unused). Jumping directly to the next level at which a difference actually has to be
covered should give an estimated 2–5×.

## Sound optimisations that were applied

These change no result — the counts `54 / 138 / 114 / 0 / 2` are reproduced exactly.

* **OPT-A** — the "all top differences covered" test was an `O(t)` loop. Since level `t−1`
  already verified everything above `m−t+1`, and multiplicities never decrease, only the
  single new difference `m−t` needs re-checking: `O(1)`.
* **OPT-C** — when `m−t` is still uncovered, the only pairs that can still realise it are
  `(t, m)` and `(0, m−t)`; since label 0 is in X and label m is in Y, this forces label `t`
  into X or label `m−t` into Y, so 4 of the 9 branches are skipped without any work.

Net effect on n = 7: **29.8 s → 23.5 s (1.27×)**, identical node count and identical output.

* **Rejected:** maintaining an `uncov` counter for a capacity bound. It pruned only 0.6% of
  nodes while the extra branch in the innermost loop cost 2× in wall-clock time (29.8 s →
  60.2 s). Measured and reverted.


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
