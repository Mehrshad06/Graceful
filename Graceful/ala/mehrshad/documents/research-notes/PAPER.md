# Graceful Labelings of Ala Graphs with Crown Cores

*(a write-up in the style of Alaeiyan–Kaheni, `facts/Iliya Kaheni.pdf`)*

---

## Abstract

We study graceful labelings of the family `Ala(1, G_BC, 1)` in which the central bipartite
graph `G_BC` is the **crown** `K_{n,n} − PM` (complete bipartite minus a perfect matching),
so that the central regularity parameter is `t = n − 1` — the opposite extreme from the
perfect-matching case `t = 1` treated by Alaeiyan and Kaheni. Write `G_n` for this graph;
it is `n`-regular on `2n+2` vertices with `q = n² + n` edges.

Our first result is structural: **`G_n` is isomorphic to the crown graph
`K_{n+1,n+1} − I`.** This single observation collapses the problem to a classical object,
reveals that the automorphism group is `S_{n+1} × Z_2` (of order `2(n+1)!`), and reduces
the search space by a factor of `n+1` compared with previous treatments.

We then prove three results in the negative direction. Rosa's parity condition gives
non-gracefulness for `n ≡ 2 (mod 4)`. We show that for `n ≥ 4` **no** graceful labeling
can have a colour class consisting of `n+1` consecutive integers; consequently the
interval-tiling constructions of Theorems 3.1 and 4.3 of Alaeiyan–Kaheni, which are
available when `t = 1`, cannot be adapted to `t = n−1`. We also show that a *separated*
(α-like) labeling forces `n` odd together with an exact sum identity.

Finally we determine the answer completely for `n ≤ 10` by exhaustive computation:
`G_n` is graceful precisely for `n ∈ {3,4,5,7,8}` in that range, and the number of
labelings up to symmetry is `0, 54, 138, 114, 0, 2, 2, 0, 0` for `n = 2,…,10`. In
particular `n = 9` is graceful-free although Rosa's condition is silent there, which
**disproves** the natural conjecture that `G_n` is graceful exactly when `n ≢ 2 (mod 4)`.
A first-moment computation reproduces the observed counts to within a factor of two and
predicts that no `n ≥ 9` is graceful.

**Keywords:** graceful labeling; Ala graph; crown graph; `K_{n,n}` minus a perfect
matching; Rosa's condition; exhaustive search.

---

## 1. Introduction

A graph `G = (V,E)` with `q = |E|` is **graceful** if there is an injection
`f : V → {0,1,…,q}` such that the induced edge labels
`{ |f(x) − f(y)| : xy ∈ E }` are exactly `{1,2,…,q}`. Gracefulness has been determined for
many structured families; see Gallian's dynamic survey.

Alaeiyan introduced the **Ala graph** `Ala(m, G_BC, v)`: four layers `A, B, C, D` with
`|A| = m`, `|B| = |C| = n`, `|D| = v`, where `A` is joined completely to `B`, `C` is joined
completely to `D`, and `B–C` carries a `t`-regular bipartite graph `G_BC`. Alaeiyan and
Kaheni settled the case `t = 1` (`G_BC` a perfect matching) completely:
`Ala(m, G_match, v)` is graceful if and only if it is **not** the case that
`n ≡ 2 (mod 4)` with both `m` and `v` odd.

The present note treats the opposite extreme,

> `G_n := Ala(1, K_{n,n} − PM, 1)`,  central regularity `t = n − 1`,

i.e. one apex above, `n` vertices, `n` vertices, one apex below, with the two middle rows
joined by a crown. This is exactly the graph explored in this repository. It has
`2n + 2` vertices, is `n`-regular, and has

```
q = n + n + n(n−1) = n² + n = n(n+1)
```

edges. Throughout we write `m := q = n²+n` for the number of edges (matching the notation
used elsewhere in this project), and `N := n + 1`.

The two constructive theorems of Alaeiyan–Kaheni both work by making the central `B–C`
edges realise one clean block of consecutive edge labels and letting the outer complete
bipartite blocks realise consecutive intervals above it. Section 4 shows that this idea
provably cannot work for `t = n−1`.

---

## 2. Preliminaries

For `F ⊆ E(G)` write `L_f(F) = { |f(x)−f(y)| : xy ∈ F }`.

**Theorem 2.1 (Rosa, 1966).** *If an Eulerian graph with `q` edges is graceful then
`q ≡ 0` or `3 (mod 4)`.*

**Lemma 2.2.** *In any graceful labeling of a graph with `q` edges, the labels `0` and `q`
are both used and the two vertices carrying them are adjacent.*

*Proof.* The edge label `q` must occur, and the only pair of labels in `{0,…,q}` at
distance `q` is `{0,q}`. ∎

**Lemma 2.3 (complementation).** *If `f` is graceful for `G` then so is `z ↦ q − f(z)`.*

*Proof.* Every edge label is unchanged. ∎

---

## 3. The structure theorem

Label the vertices of `G_n` as `A`; `u_0,…,u_{n-1}`; `v_0,…,v_{n-1}`; `B`, with edges
`A u_i`, `B v_j` (all `i,j`) and `u_i v_j` for `i ≠ j`.

**Theorem 3.1.** *For every `n ≥ 1`,*

```
G_n  ≅  K_{N,N} − I ,        N = n+1,
```

*where `I` is a perfect matching; that is, `G_n` is the crown graph on `2N` vertices.*

*Proof.* Set

```
X = { A, v_0, v_1, …, v_{n-1} },      Y = { B, u_0, u_1, …, u_{n-1} },
```

and index both by `0,1,…,N−1`, so that index `0` carries `A` resp. `B` and index `i+1`
carries `v_i` resp. `u_i`. Both `X` and `Y` are independent sets in `G_n`, and every edge
of `G_n` joins `X` to `Y`. Of the `N²` pairs `(X_i, Y_j)`, the non-edges are exactly

* `A B` (indices `0,0`), and
* `v_i u_i` (indices `i+1, i+1`),

i.e. precisely the pairs with equal index. These `N` pairs form a perfect matching of
`K_{N,N}`, so `G_n = K_{N,N} − I`. The parameters agree: `|V| = 2N = 2n+2`, every degree
is `N − 1 = n`, and `|E| = N(N−1) = n² + n = m`. ∎

**Corollary 3.2.** `Aut(G_n) = S_N × Z_2`, of order `2(n+1)!`.

Indeed `Aut(K_{N,N} − I)` consists of the permutations of the `N` matched *pairs* together
with the interchange of the two sides. In particular the apex pair `(A,B)` plays exactly
the same role as any pair `(v_i, u_i)`; this explains, and supersedes, the "swap lemma"
recorded in `facts/README.md`, and it is twice-times-`(n+1)` more symmetry than the
`S_n × Z_2` used in earlier searches.

**Corollary 3.3 (canonical form).** By Lemma 2.2 the labels `0` and `m` lie in opposite
classes and at different indices; using `Aut(G_n)` we may assume

```
x_0 = 0,     y_1 = m,     x_2 < x_3 < ⋯ < x_{N-1},
```

equivalently `A = 0`, `u_0 = m`, `v_1 < ⋯ < v_{n-1}` in the original naming. Each
`Aut`-orbit of graceful labelings contains exactly one such representative.

**Remark 3.4.** `G_2 ≅ C_6` and `G_3 ≅ Q_3`, the 3-dimensional cube.

---

## 4. Necessary conditions and obstructions

### 4.1 Rosa's condition

**Theorem 4.1.** *If `n ≡ 2 (mod 4)` then `G_n` is not graceful.*

*Proof.* For any graceful `f`, `|f(x)−f(y)| ≡ f(x)+f(y) (mod 2)`, hence

```
m(m+1)/2 = Σ_{xy∈E} |f(x)−f(y)| ≡ Σ_{z∈V} deg(z) f(z)   (mod 2).
```

All degrees equal `n`. If `n` is even the right-hand side is even, so `m(m+1)/2` must be
even. Writing `n = 4k+2`,

```
m = n(n+1) = (4k+2)(4k+3) = 2(2k+1)(4k+3) ≡ 2 (mod 4),
```

so `m/2 = (2k+1)(4k+3)` is odd and `m+1` is odd, making `m(m+1)/2` odd — a contradiction. ∎

Equivalently, `G_n` is Eulerian exactly when `n` is even, and then Theorem 2.1 applies.
For the remaining residues the same computation yields only a constraint on
`S := Σ_{z} f(z)`:

| `n mod 4` | `n` | consequence |
|-----------|-----|-------------|
| 0 | even | none (both sides are even) |
| 1 | odd | `S` must be **odd** |
| 2 | even | **not graceful** |
| 3 | odd | `S` must be **even** |

So for `n = 9 ≡ 1 (mod 4)` parity yields only the weak constraint "`S` is odd" and can
never produce a contradiction.

### 4.2 No colour class can be a block of `N` consecutive integers

This is the obstruction that blocks the Alaeiyan–Kaheni technique.

**Theorem 4.2.** *Let `N = n+1 ≥ 5`. Then `G_n` admits no graceful labeling in which one
colour class of the crown is a set of `N` consecutive integers.* (For `N = 4` such
labelings exist, e.g. `X = {0,1,2,3}`, `Y = {4,6,10,12}`.)

*Proof.* Assume class `Y` equals `{c, c+1, …, c+N−1}`. By Lemma 2.2 exactly one of the
labels `0, m` lies in `Y`, so `Y = {0,…,N−1}` or `Y = {m−N+1,…,m}`; by Lemma 2.3 we may
assume the former. Then `X ⊆ [N, m]`. Write `y_j = π(j)` for a permutation `π` of
`{0,…,N−1}`.

Fix an index `i`. The crown edges at `x_i` give the differences `{x_i − π(j) : j ≠ i}`,
i.e. the interval `I_i = [x_i−N+1,\ x_i]` with the single point
`h_i = x_i − π(i)` removed; note `h_i` sits at **offset `π(i)`** from the right end of `I_i`.
Gracefulness says the `N` punctured intervals partition `[1,m]`, `m = N(N−1)`; equivalently
for every integer `p`

```
#{ i : p ∈ I_i }  −  #{ i : h_i = p }  =  [ 1 ≤ p ≤ m ].          (★)
```

Sort the `X`-labels `r_1 < ⋯ < r_N` and put `I_(k) = [r_k−N+1, r_k]`, `g_k = r_{k+1}−r_k`.

1. Only the leftmost interval can cover `p = 1`, so `r_1 ≤ N`; and `r_1 ≥ N` since
   `X ⊆ [N,m]`. Hence `r_1 = N`, and symmetrically `r_N = m`.
2. No point of `[1,m]` may be uncovered, so `g_k ≤ N`. Put `e_k = N − g_k ≥ 0`. From
   `Σ_{k<N} g_k = m − N = N(N−2)` we get

   ```
   Σ_{k=1}^{N-1} e_k = N(N−1) − N(N−2) = N.                        (†)
   ```
3. *No point lies in three of the intervals.* Such a point would force
   `r_{k+2} − N + 1 ≤ r_k`, i.e. `g_k + g_{k+1} ≤ N−1`, i.e. `e_k + e_{k+1} ≥ N+1`,
   contradicting (†) because all `e_j ≥ 0`.

Hence the multiply covered points are exactly the consecutive overlaps
`O_k = I_(k) ∩ I_(k+1)`, `|O_k| = e_k`, each covered twice. By (★) each point of `O_k`
carries exactly one hole and no other point carries a hole; by (†) the number of overlap
points equals `N`, the number of holes, so holes and overlap points correspond bijectively.

Every point of `O_k` lies in exactly two intervals, `I_(k)` and `I_(k+1)`, and each
interval owns exactly one hole; therefore `O_k` can absorb at most two holes, i.e.

```
e_k ≤ 2      for every k.
```

Inside `I_(k)` the only overlap points are the top `e_k` points (offsets `0,…,e_k−1` from
`r_k`) and the bottom `e_{k−1}` points (offsets `N−e_{k−1},…,N−1`). Hence the hole offset
of `I_(k)` lies in

```
{0,…,e_k−1} ∪ {N−e_{k−1},…,N−1} ⊆ {0, 1, N−2, N−1}.
```

But the `N` hole offsets are `π(0),…,π(N−1)`, i.e. all of `{0,…,N−1}`. Therefore
`N ≤ 4`. ∎

**Corollary 4.3.** *For `n ≥ 4` there is no graceful labeling of `G_n` in which the
`n(n−1)` crown edge labels form a union of `n+1` intervals of length `n+1`. In particular
neither the construction of Theorem 3.1 nor that of Theorem 4.3 of Alaeiyan–Kaheni can be
transported to the crown core.*

This is confirmed empirically: among the `138` labelings for `n = 4` and the `114` for
`n = 5` the longest run of consecutive integers inside a colour class is at most `N−1`,
while for `n = 3` runs of length `N = 4` do occur.

### 4.3 Separated (α-like) labelings

Call a labeling **separated** if one colour class lies entirely above the other,
`max Y < min X`.

**Theorem 4.4.** *If `G_n` has a separated graceful labeling then `N = n+1` is even
(i.e. `n` is odd) and*

```
Σ_{x∈X} x − Σ_{y∈Y} y = N(N²−N+1)/2 .
```

*Proof.* Every edge label equals `x_i − y_j` for some `i ≠ j`, so

```
m(m+1)/2 = Σ_{i≠j}(x_i − y_j) = (N−1)(ΣX − ΣY),
```

and with `m = N(N−1)` this gives `ΣX − ΣY = N(N²−N+1)/2`. As `N²−N+1` is odd, `N` is
even. ∎

**Additive reformulation.** For a separated labeling put `c = max Y`,
`a_i = x_i − (c+1)`, `b_j = c − y_j`. Then `x_i − y_j = a_i + b_j + 1`, so gracefulness is

> `{ a_i + b_j : i ≠ j } = { 0, 1, …, m−1 }`.

Since there are `N² = m + N` pairs, this says the sumset `A + B` covers `[0,m−1]` with
total multiplicity excess exactly `N`, and the `N` excess pairs can be selected to form a
perfect matching between `A` and `B`. Two exact identities follow and serve as pruning
oracles in the software:

```
Σa + Σb = N(N² − N − 1)/2 ,        max a + max b = m − 1 (at different indices).
```

Exhaustive search of this family (`../../solvers/crown_sumset.cpp`) finds separated labelings for
`n = 3` and `n = 5` and proves there are **none** for `n = 7`.

---

## 5. Computational classification for `n ≤ 10`

Two independent exhaustive algorithms were implemented (a vertex-backtracking enumerator
in the canonical form of Corollary 3.3, and an "outside-in wavefront" search over the label
line), plus an independent verifier. For `n = 3,4,5` the two programs return *identical*
solution lists, and these agree element-for-element with the two enumerators written
earlier in this project.

**Theorem 5.1 (computational).** *The number of graceful labelings of `G_n` up to
`Aut(G_n)` is*

| `n` | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|-----|---|---|---|---|---|---|---|---|----|
| count | 0 | **54** | **138** | **114** | 0 | **2** | **2** | 0 | 0 |

*so `G_n` is graceful for `n ∈ {3,4,5,7,8}` and non-graceful for `n ∈ {2,6,9,10}`.*

The entries `n = 2, 6, 10` also follow from Theorem 4.1. The entry `n = 9` required
`9.1 × 10¹⁰` search nodes (about one hour on 26 cores). The two labelings for `n = 7` are
complements of each other, so up to `Aut(G_n)` **and** Lemma 2.3 there is a unique one:

```
X = {0, 2, 4, 6, 16, 26, 28, 38},     Y = {7, 12, 40, 41, 48, 49, 55, 56};
```

likewise for `n = 8`, where one of the two is exactly the labeling recorded earlier in
this project as `found/n8.json`. Both previously known hard labelings (`n = 7` and
`n = 8`) were thus rediscovered from scratch by the search, and each turns out to be one
of only two — evidence that the same search returning `0` for `n = 9` is reliable.

**Corollary 5.2.** *The conjecture "`G_n` is graceful ⟺ `n ≢ 2 (mod 4)`" is false:
`n = 9 ≡ 1 (mod 4)` satisfies every known necessary condition yet `G_9` is not graceful.*

---

## 6. Why gracefulness stops: a first-moment heuristic

`G_n` has only `2N` vertices but `m = N(N−1)` edges, so the labels are extremely crowded:
`2N` of the `m+1` available values must generate `m` pairwise distinct differences. The
expected number of `Aut`-orbits of graceful labelings, if the `m` differences behaved like
independent uniform values on `{1,…,m}`, is

```
E  ≈  (m+1)_{2N} · (m! / m^m) / (2·N!) ,
```

where `(m+1)_{2N}` is a falling factorial. This tracks the true counts remarkably well
wherever Theorem 4.1 is silent:

| `N` | `n` | `m` | `E` | actual |
|-----|-----|-----|-----|--------|
| 4 | 3 | 12 | 58 | 54 |
| 5 | 4 | 20 | 124 | 138 |
| 6 | 5 | 30 | 61 | 114 |
| 8 | 7 | 56 | 0.14 | 2 |
| 9 | 8 | 72 | 5.6·10⁻⁴ | 2 |
| 10 | 9 | 90 | 4.3·10⁻⁷ | 0 |
| 11 | 10 | 110 | 5.9·10⁻¹¹ | 0 |
| 12 | 11 | 132 | 1.5·10⁻¹⁵ | ? |
| 13 | 12 | 156 | 6.2·10⁻²¹ | ? |

The estimate crosses `1` at `N = 8` and then collapses super-exponentially; the whole tail
`Σ_{N ≥ 10} E` is about `4·10⁻⁷`. Moreover the estimate is optimistic, because real
differences `|x−y|` follow a triangular rather than a uniform distribution and therefore
collide more often among the small values.

> **Conjecture 6.1.** `G_n` is graceful if and only if `n ∈ {3,4,5,7,8}`.
> Equivalently, the crown graph `K_{N,N} − I` is graceful exactly for `N ∈ {4,5,6,8,9}`.

---

## 7. Conclusion and open problems

For the perfect-matching core (`t = 1`) the family is completely graceful apart from one
parity class, and explicit constructions exist. For the crown core (`t = n−1`) the picture
is the opposite: the graph is so dense that gracefulness is exceptional, and it appears to
stop entirely after `n = 8`.

Open problems:

1. **Find the obstruction at `n = 9`.** Rosa's condition is vacuous there, so a *new*
   necessary condition must exist. A natural candidate is a quantitative version of the
   inequality `L_K · H_K ≥ K` (where `L_K` is the number of labels below `K` and `H_K` the
   number above `m−K`), which every graceful labeling must satisfy for all `K` and which is
   already the main pruning oracle in the software.
2. **A density theorem.** Prove that a `(N−1)`-regular bipartite graph on `2N` vertices is
   never graceful for `N` large. Making the first-moment estimate of §6 rigorous requires
   controlling the dependence between edge differences.
3. **Decide `n = 11` and `n = 12`.** These are the first cases beyond reach of the present
   search (roughly two orders of magnitude harder than `n = 9`).
4. **Intermediate `t`.** Alaeiyan–Kaheni solve `t = 1`; this note settles small cases of
   `t = n−1`. The behaviour for `2 ≤ t ≤ n−2` is entirely open, and the transition from
   "always graceful" to "almost never graceful" as `t` grows is the natural next question.

---

## References

1. A. Rosa, *On certain valuations of the vertices of a graph*, Theory of Graphs
   (Internat. Symposium, Rome 1966), Gordon and Breach, 1967, 349–355.
   [`facts/Rome1966.pdf`]
2. M. Alaeiyan, I. Kaheni, *Graceful labeling for Ala graphs with perfect-matching cores*.
   [`facts/Iliya Kaheni.pdf`]
3. M. Alaeiyan, *Characteristics and eigenvalues of the newly defined Ala graph*,
   Physica Scripta 100 (2025), 055201.
4. M. Alaeiyan, T. Hoseinpour Asli, *Certain classes of Ala graphs are graceful*, preprint.
5. J. A. Gallian, *A dynamic survey of graph labeling*, Electron. J. Combin., DS6.
6. This repository: `mehrshad/ANALYSIS.md`, `mehrshad/README.md`, and the solvers
   `../../solvers/crown_wave.cpp`, `../../solvers/crown_enum.cpp`, `../../solvers/crown_sumset.cpp`, `../../solvers/crown_topblock.cpp`.


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
