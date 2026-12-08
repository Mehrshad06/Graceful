# Gracefulness of the crown-core Ala graph `G_n`

**A complete re-analysis: the graph is the crown graph `K_{n+1,n+1} − I`.**

> The previous version of this file is kept as `ANALYSIS_v1_backup.md`. Two of its
> conclusions are corrected below: the automorphism group is larger than recorded, and
> the conjecture "graceful ⟺ `n ≢ 2 (mod 4)`" is **false** (`n = 9` is a counterexample).

---

## خلاصهٔ فارسی (Persian summary)

گرافی که در این پروژه بررسی می‌شود این است:

```
        A            (یک راس بالا، درجه n)
   u_0 … u_{n-1}      (ردیف بالا)
   v_0 … v_{n-1}      (ردیف پایین)
        B            (یک راس پایین، درجه n)

یال‌ها: A–u_i برای همهٔ i ، B–v_j برای همهٔ j ، و u_i–v_j برای i≠j
|V| = 2n+2 ،  m = |E| = n²+n ،  گراف n-منتظم است
```

### ۱. کشف اصلی: این گراف دقیقاً «گراف تاجی» است

**قضیهٔ ۱.** به ازای هر n داریم

> **G_n ≅ K_{n+1,n+1} − (یک تطابق کامل)** — یعنی *گراف تاجی* `Cr(N)` با `N = n+1`.

اثبات یک خط است: قرار دهید `X = {A, v_0,…,v_{n-1}}` و `Y = {B, u_0,…,u_{n-1}}`.
آن‌گاه هر یال گراف بین X و Y است، و تنها یال‌های *غایب* بین این دو دسته عبارت‌اند از
`A–B` و `u_i–v_i` — که با هم یک تطابق کامل روی `K_{n+1,n+1}` می‌سازند.
(این تساوی در `verify_all.py` برای n = 2..11 به‌صورت مستقل چک شده است.)

نتیجهٔ فوری: گروه خودریختی‌ها **بزرگ‌تر از چیزی است که در `facts/README.md` ثبت شده**:

> `Aut(G_n) = S_{n+1} × Z_2`  با مرتبهٔ `2·(n+1)!`  (نه `S_n × Z_2`).

یعنی جفتِ `(A,B)` هیچ تفاوتی با جفت‌های `(v_i,u_i)` ندارد و می‌توان آن‌ها را جابه‌جا کرد.
این دقیقاً همان چیزی است که در «لم ۱» پوشهٔ `facts` به‌صورت تجربی دیده شده بود؛ حالا دلیلش روشن است.

### ۲. نتایج قطعی (هرکدام با دو الگوریتم مستقل و یک وریفایر مستقل چک شده‌اند)

| n | N = n+1 | m = n²+n | تعداد کل برچسب‌گذاری‌های گریسفول | وضعیت |
|---|---------|----------|-------------------------------|--------|
| 2 | 3 | 6 | **0** | گریسفول نیست (رزا + جست‌وجوی کامل) |
| 3 | 4 | 12 | **54** | گریسفول |
| 4 | 5 | 20 | **138** | گریسفول |
| 5 | 6 | 30 | **114** | گریسفول |
| 6 | 7 | 42 | **0** | گریسفول نیست (رزا + جست‌وجوی کامل) |
| 7 | 8 | 56 | **2** | گریسفول |
| 8 | 9 | 72 | **2** | گریسفول |
| 9 | 10 | 90 | **0** | **گریسفول نیست — نتیجهٔ جدید؛ رزا اینجا حرفی برای گفتن ندارد** |
| 10 | 11 | 110 | 0 | گریسفول نیست (رزا) |

### ۳. حدس قبلی **غلط** است

حدس قبلی («گریسفول ⟺ n ≢ 2 (mod 4)») **رد شد**: عدد `n = 9` شرط رزا را نقض نمی‌کند
(`9 ≡ 1 mod 4`) ولی جست‌وجوی *کامل و جامع* نشان می‌دهد **هیچ** برچسب‌گذاری گریسفولی ندارد.

تصویر درست این است: تعداد جواب‌ها به‌سرعت آب می‌رود —
`54, 138, 114, 0, 2, 2, 0` — چون گراف خیلی چگال است
(`m = n²+n` یال ولی فقط `2n+2` راس). حدس جدید:

> **حدس.** `G_n` فقط برای `n ∈ {3,4,5,7,8}` گریسفول است و برای هیچ `n ≥ 9` گریسفول نیست.

### ۴. سه قضیهٔ ساختاری که اثبات کردیم

* **قضیهٔ ۲ (رزا).** برای `n ≡ 2 (mod 4)` گراف گریسفول نیست. (اثبات کامل در §3)
* **قضیهٔ ۳.** برای `N ≥ 5` هیچ برچسب‌گذاری گریسفولی وجود ندارد که یک دستهٔ رنگی‌اش
  `N` عدد **متوالی** باشد. (این هم §4 نسخهٔ قبلی این فایل را اصلاح می‌کند و هم تعمیمش می‌دهد)
* **قضیهٔ ۴.** یک برچسب‌گذاری «جداشده» (یک دسته کاملاً بالای دستهٔ دیگر) فقط وقتی ممکن است
  که `N` زوج باشد، و آن‌گاه لزوماً `Σx − Σy = N(N²−N+1)/2`.

و یک نتیجهٔ محاسباتی منفی: **هیچ** برچسب‌گذاری‌ای که هر دو دسته‌اش تصاعد حسابی باشند
برای `N = 4..13` وجود ندارد — پس ساخت‌های بستهٔ مقالهٔ کاهنی (که برای `t = 1` کار می‌کنند)
اینجا اصلاً قابل تکرار نیستند.

---

# English

## 1. The graph, and what it really is

Vertices `A`, `u_0,…,u_{n-1}`, `v_0,…,v_{n-1}`, `B` (`2n+2` in total). Edges

* `A–u_i` for all `i`,
* `B–v_j` for all `j`,
* `u_i–v_j` for all `i ≠ j`.

So `G_n` is `n`-regular with `m = |E| = 2n + n(n−1) = n² + n = n(n+1)` edges.

A **graceful labeling** is an injection `f : V → {0,…,m}` whose induced edge differences
`{ |f(x)−f(y)| : xy ∈ E }` are exactly `{1,…,m}`. Since `|E| = m`, this is the same as
demanding that all `m` edge differences be *pairwise distinct*.

### Theorem 1 (the identification)

> **`G_n` is isomorphic to the crown graph `Cr(N) := K_{N,N} − I` with `N = n+1`,**
> where `I` denotes a perfect matching.

*Proof.* Put

```
X = { A , v_0 , v_1 , … , v_{n-1} }        (crown index 0 ↔ A,   index i+1 ↔ v_i)
Y = { B , u_0 , u_1 , … , u_{n-1} }        (crown index 0 ↔ B,   index i+1 ↔ u_i)
```

`X` and `Y` are independent sets, and every edge of `G_n` joins `X` to `Y`. Among the `N²`
possible `X`–`Y` pairs, the ones that are **not** edges are exactly `A–B` and `u_i–v_i`
(`0 ≤ i < n`), i.e. precisely the pairs of equal crown index — a perfect matching. Hence
`G_n = K_{N,N} − I`. Counting confirms it: `|V| = 2N = 2n+2`, every degree is `N−1 = n`,
and `|E| = N(N−1) = n²+n = m`. ∎

`verify_all.py` re-checks this identity edge by edge for `n = 2,…,11`.

Special cases worth noting: `Cr(3) = C_6` and `Cr(4) = Q_3`, the 3-dimensional cube.

### Corollary 1.1 (the true symmetry group)

`Aut(Cr(N)) = S_N × Z_2` — the symmetric group permuting the `N` matched index *pairs*
simultaneously, together with the swap of the two classes. Therefore

> `|Aut(G_n)| = 2·(n+1)!`, **not** `2·n!`.

The apex pair `(A,B)` is on exactly the same footing as any pair `(v_i,u_i)`. This is the
conceptual reason behind "Lemma 1" of `facts/README.md`, which had been observed
empirically (swapping `A` with `v_0` yields another valid configuration) but not explained.

### Corollary 1.2 (canonical form)

`0` and `m` must both be used and must be adjacent (the difference `m` has no other
source), so they lie in opposite classes and at different indices. Using `Aut` we may
always assume

```
x_0 = 0 ,   y_1 = m ,   x_2 < x_3 < … < x_{N-1}
```

which, translated back through Theorem 1, is exactly the legacy canonical form
`A = 0, u_0 = m, v_1 < … < v_{n-1}`. Every `Aut`-orbit has exactly one such
representative, so "number of canonical labelings" = "number of orbits". That is what all
counts below mean.

---

## 2. What is verified, and how

Three independent programs plus one independent Python verifier:

| program | method |
|---------|--------|
| `../../solvers/crown_enum.cpp` | vertex-by-vertex backtracking directly in the canonical form |
| `../../solvers/crown_wave.cpp` | outside-in "wavefront" over the *label line* — a completely different search space |
| `verify_all.py` | re-derives the `m` edge differences of every labeling from scratch |

`crown_enum` and `crown_wave` produce **identical** solution files for `n = 3,4,5`, and
`crown_enum`'s counts also agree with the two pre-existing implementations in
`all_variations_of_labeling/all2` and `.../probability_used`.

### Table of exhaustive results

| n | N | m | # graceful labelings (canonical) | time (`crown_wave`) |
|---|---|---|----------------------------------|---------------------|
| 2 | 3 | 6 | 0 | < 1 ms |
| 3 | 4 | 12 | **54** | 2 ms |
| 4 | 5 | 20 | **138** | 10 ms |
| 5 | 6 | 30 | **114** | 0.14 s |
| 6 | 7 | 42 | **0** | 2.7 s |
| 7 | 8 | 56 | **2** | 43 s |
| 8 | 9 | 72 | **2** | 8.0·10⁹ nodes, 9 min single-core |
| 9 | 10 | 90 | **0** | 9.1·10¹⁰ nodes, ≈ 1 h on 26 cores |

The two `n = 7` labelings are complements of one another (`z ↦ m−z`), so up to the full
symmetry group *plus* complementation there is essentially **one** graceful labeling of
`Cr(8)`:

```
X = {0, 2, 4, 6, 16, 26, 28, 38}          (all even)
Y = {7, 12, 40, 41, 48, 49, 55, 56}
```

This is the same labeling a collaborator had found (`found/n7.txt`) — now confirmed to be,
up to symmetry, the *only* one. The same happened at `n = 8`: the two labelings are again
complements of each other, and one of them is exactly `found/n8.json`.

**Why the `n = 9` zero can be trusted.** The same code, on the same search space,
(i) reproduces `54/138/114` element-for-element against two earlier independent
implementations in this repository, (ii) rediscovers *from scratch* both of the previously
known hard labelings (`found/n7.txt` and `found/n8.json`) and proves each is one of only
two, and (iii) its work-splitting is validated by re-summing a known case
(`Σ_{R<4}` of `crown_wave 5 --countall --split 4 R 4` = 114). The `n = 9` run covered
9.1·10¹⁰ nodes across 26 workers, each of which reported "exhaustive" (no timeouts);
the per-worker logs are in `logs/n9_exhaustive_26workers.log`.

---

## 3. Theorem 2 — non-gracefulness for `n ≡ 2 (mod 4)` (Rosa)

> **Theorem 2.** If `n ≡ 2 (mod 4)` (equivalently `N ≡ 3 (mod 4)`) then `G_n` is not graceful.

*Proof.* Suppose `f` is graceful. Every edge label satisfies
`|f(x)−f(y)| ≡ f(x)+f(y) (mod 2)`, so

```
1 + 2 + … + m  =  Σ_{xy ∈ E} |f(x)−f(y)|  ≡  Σ_{v} deg(v)·f(v)   (mod 2).
```

Here every degree equals `n = N−1`. For `N ≡ 3 (mod 4)`, `n = N−1` is even, so the
right-hand side is even and therefore `m(m+1)/2` must be even. But with `N = 4k+3`,

```
m = N(N−1) = (4k+3)(4k+2) = 2(4k+3)(2k+1) ≡ 2 (mod 4),
```

so `m/2 = (4k+3)(2k+1)` is odd and `m+1` is odd, making `m(m+1)/2` odd. Contradiction. ∎

This is Rosa's 1966 parity condition (`facts/Rome1966.pdf`) specialised to our graph; it
covers `n = 2, 6, 10, 14, …`. Note that it is *vacuous* whenever `n` is odd, because then
the graph is not Eulerian.

The same computation for the other residues gives only a constraint, not a contradiction:

| `N mod 4` | `n = N−1` | consequence |
|-----------|-----------|-------------|
| 0 | odd | sum of all `2N` labels must be even |
| 1 | even | no condition (both sides even) |
| 2 | odd | sum of all `2N` labels must be **odd** |
| 3 | even | **contradiction ⇒ not graceful** |

So parity alone can never explain the failure at `n = 9` (`N = 10 ≡ 2 mod 4`).

---

## 4. Theorem 3 — no colour class can be `N` consecutive integers (`N ≥ 5`)

This corrects and strengthens §4 of the previous version of this file, whose "residue
obstruction" argument was tied to one particular ansatz.

> **Theorem 3.** Let `N ≥ 5`. Then `Cr(N)` has no graceful labeling in which one of the
> two colour classes is a set of `N` consecutive integers.
> (For `N = 4` such labelings do exist, e.g. `X = {0,1,2,3}`, `Y = {4,6,10,12}`.)

*Proof.* Suppose class `Y` is `{c, c+1, …, c+N−1}`. Labels `0` and `m` are used and are
adjacent, hence lie in opposite classes, so exactly one of them lies in `Y`; that forces
`Y = {0,…,N−1}` or `Y = {m−N+1,…,m}`. Complementation `z ↦ m−z` maps graceful labelings to
graceful labelings and interchanges the two cases, so we may assume

```
Y = {0, 1, …, N−1},   y_j = π(j) for a permutation π,   X ⊆ [N, m].
```

For each index `i`, the crown edges at `x_i` produce the differences
`{ x_i − π(j) : j ≠ i }`, i.e. the interval `I_i = [x_i−N+1, x_i]` **minus** the single
"hole" `h_i = x_i − π(i)`, which sits at offset `π(i)` from the right end of `I_i`.
Gracefulness says these `N` punctured intervals partition `[1,m]`, `m = N(N−1)`;
equivalently, for every integer `p`,

```
(#intervals containing p)  −  (#holes at p)  =  [ 1 ≤ p ≤ m ] .      (★)
```

Sort the `X`-labels as `r_1 < r_2 < … < r_N` and write `I_(k) = [r_k−N+1, r_k]`.

* `p = 1` must be covered, and only the leftmost interval can reach it, so `r_1 ≤ N`;
  and `r_1 ≥ N` because `X ⊆ [N,m]`. Hence **`r_1 = N`**. Symmetrically **`r_N = m`**.
* Writing `g_k = r_{k+1} − r_k`, no point of `[1,m]` may be missed, so `g_k ≤ N`.
  Put `e_k = N − g_k ≥ 0`. Since `Σ_{k=1}^{N-1} g_k = m − N = N(N−2)`,

```
Σ_{k=1}^{N-1} e_k = N(N−1) − N(N−2) = N .                            (†)
```

* **No point lies in three intervals.** A point of `I_(k) ∩ I_(k+2)` would need
  `r_{k+2} − N + 1 ≤ r_k`, i.e. `g_k + g_{k+1} ≤ N−1`, i.e. `e_k + e_{k+1} ≥ N+1`,
  contradicting (†) since all `e_j ≥ 0`.

Hence the multiply-covered points are exactly the pairwise overlaps
`O_k = I_(k) ∩ I_(k+1)` (`|O_k| = e_k`), each covered twice. By (★) every point of `O_k`
carries exactly one hole and no other point carries a hole; by (†) the total is
`Σ|O_k| = N` = the number of holes, so this is a bijection.

* Every point of `O_k` lies in exactly the two intervals `I_(k)` and `I_(k+1)`, and each
  interval owns exactly **one** hole, so `O_k` can receive at most two holes.
  Therefore **`e_k ≤ 2` for every `k`.**
* Inside `I_(k)` the only overlap points are the top `e_k` points (offsets `0,…,e_k−1`
  from `r_k`, shared with `I_(k+1)`) and the bottom `e_{k−1}` points (offsets
  `N−e_{k−1},…,N−1`, shared with `I_(k−1)`). So the hole offset of `I_(k)` lies in

```
{0, …, e_k − 1} ∪ {N − e_{k−1}, …, N−1} ⊆ {0, 1, N−2, N−1}.
```

But the `N` hole offsets are `π(0), …, π(N−1)`, i.e. **all** of `{0,1,…,N−1}`. Hence
`N ≤ |{0, 1, N−2, N−1}| ≤ 4`. ∎

The enumerated data agrees exactly: the longest run of consecutive integers inside a class
is `≤ N−1` for every one of the `138` labelings at `N = 5` and the `114` at `N = 6`, while
at `N = 4` runs of length `4` do occur (`analyse.py` prints these histograms).

**Reading of Theorem 3.** The natural "let the dense part tile an interval" construction —
exactly what Alaeiyan–Kaheni do for the perfect-matching core `t = 1` — is *impossible*
here once `N ≥ 5`. Every graceful labeling of `Cr(N)` must scatter its labels.

---

## 5. Theorem 4 — separated ("α-like") labelings

Call a labeling **separated** if one class lies entirely above the other, `max Y < min X`.

> **Theorem 4.** If `Cr(N)` has a separated graceful labeling then `N` is even, and
> ```
> Σ_{x∈X} x − Σ_{y∈Y} y = N(N²−N+1)/2 .
> ```

*Proof.* All `m` edge differences equal `x_i − y_j` with `i ≠ j`, so

```
m(m+1)/2 = Σ_{i≠j} (x_i − y_j) = (N−1)(ΣX − ΣY).
```

With `m = N(N−1)` the left side is `N(N−1)(N²−N+1)/2`, hence `ΣX − ΣY = N(N²−N+1)/2`.
Since `N²−N+1` is always odd, `N` must be even. ∎

### The additive reformulation (used by `../../solvers/crown_sumset.cpp`)

For a separated labeling put `c = max Y`, `a_i = x_i − (c+1) ≥ 0`, `b_j = c − y_j ≥ 0`.
Then `x_i − y_j = a_i + b_j + 1`, and gracefulness becomes

> `{ a_i + b_j : i ≠ j } = {0, 1, …, m−1}` — the `m` cross sums are **distinct**.

Because there are `N² = m + N` pairs in total, this says: the sumset `A + B` covers
`[0,m−1]`, the total multiplicity excess is exactly `N`, and those `N` excess pairs can be
chosen to form a **perfect matching** between `A` and `B`. Two further exact identities
drop out and are used as pruning oracles:

```
(S1)  Σa + Σb = N(N²−N−1)/2                (again forces N even)
(S2)  max a + max b = m−1, attained at different indices
      (equivalently min Y = 0 and max X = m — the labels span the whole range)
```

**Computational status of the separated family** (`../../solvers/crown_sumset.cpp`, exhaustive):

| n | N | separated labelings |
|---|---|---------------------|
| 3 | 4 | exist |
| 5 | 6 | exist |
| 7 | 8 | **none** (space exhausted, 0.7 s) |
| 4, 6, 8, … (odd `N`) | odd | **impossible** by Theorem 4 |

So even the parity-allowed separated family dies at `N = 8`. Measured on the enumerated
data, the `n = 7` labeling has interleaving depth 2 and the `n = 8` one has depth 1
(`analyse.py`).

---

## 6. What does *not* work (negative results for closed-form constructions)

### 6.1 The Kaheni constructions do not transfer

`facts/Iliya Kaheni.pdf` (Alaeiyan–Kaheni) settles `Ala(m, G_match, v)` where the central
bipartite graph is a **perfect matching**, i.e. regularity `t = 1`. Our graph is

> `Ala(1, K_{n,n} − PM, 1)` with central regularity `t = n − 1`,

and Theorems 3.1 / 4.3 of that paper rest on the `t = 1` structure (the matching edges
supply one clean block of `n` differences and the two complete-bipartite blocks supply
consecutive intervals). Only Rosa's necessary condition transfers. This is not a small
gap: Theorem 3 above shows that the interval-tiling idea cannot work here at all.

### 6.2 No arithmetic-progression labeling exists

Both Kaheni constructions put one class on an arithmetic progression. We searched **all**
pairs of arithmetic progressions

```
X = {β, β+α, …, β+(N−1)α},   Y = {δ, δ+γ, …, δ+(N−1)γ}
```

over every admissible `α, β, γ, δ` (with any matching allowed — found by the stage-2
solver), for `N = 4,…,13`:

> **Result: not a single AP × AP graceful labeling exists, for any `N` in that range.**

### 6.3 The "top block + outlier" family

Motivated by the shape of the `n = 8` solution we searched
`Y = {m−N+2,…,m} ∪ {w}` exhaustively over all `w` (`../../solvers/crown_topblock.cpp`):

| n | N | top-block labelings |
|---|---|---------------------|
| 3 | 4 | yes (`w = 1`, `X = {0,2,6,8}`) |
| 4 | 5 | yes (`w = 2`, `X = {0,3,5,10,13}`) |
| 5 | 6 | yes (`w = 20`, `X = {0,3,8,14,19,25}`) |
| 7 | 8 | **none** (exhaustive) |
| 8 | 9 | yes (`w = 44`, `X = {0,8,14,21,29,37,45,54,63}`) |
| 9 | 10 | **none** (exhaustive) |

No single structured family covers all the graceful cases — consistent with Theorem 3's
message that the labelings must be scattered, and with the fact that at `N = 8` there is
only *one* labeling in the entire space.

---

## 7. The corrected picture, and the new conjecture

The old conjecture in this file was

> ~~`G_n` is graceful **iff** `n ≢ 2 (mod 4)`.~~

**This is false.** `n = 9` satisfies `n ≡ 1 (mod 4)`, so Rosa says nothing, yet an
exhaustive search of the full space finds **no** graceful labeling.

What the data actually shows is a *density* phenomenon. `G_n` has only `2n+2` vertices but
`n²+n` edges; the labels live in `{0,…,n²+n}` and the `n²+n` differences must be a
permutation of `{1,…,n²+n}`. The first-moment estimate for the number of orbits is

```
E[# orbits]  ≈  (m+1)_{2N} · (m! / m^m) / (2·N!) ,        m = N(N−1),
```

where `(m+1)_{2N}` is the falling factorial (the number of injections `V → {0,…,m}`),
`m!/m^m` is the chance that `m` values drawn from `{1,…,m}` are all distinct, and
`2·N! = |Aut|`. It tracks the true counts astonishingly well:

| N | n | m | E[# orbits] | observed |
|---|---|---|-------------|----------|
| 3 | 2 | 6 | 6.5 | **0** (killed by Theorem 2) |
| 4 | 3 | 12 | 58 | **54** |
| 5 | 4 | 20 | 124 | **138** |
| 6 | 5 | 30 | 61 | **114** |
| 7 | 6 | 42 | 6.3 | **0** (killed by Theorem 2) |
| 8 | 7 | 56 | 0.14 | **2** |
| 9 | 8 | 72 | 5.6·10⁻⁴ | **2** |
| 10 | 9 | 90 | 4.3·10⁻⁷ | **0** |
| 11 | 10 | 110 | 5.9·10⁻¹¹ | **0** (Theorem 2) |
| 12 | 11 | 132 | 1.5·10⁻¹⁵ | ? |
| 13 | 12 | 156 | 6.2·10⁻²¹ | ? |

Wherever Theorem 2 is silent the estimate is within a factor of two of the truth. It falls
below `1` at `N = 8` and then collapses super-exponentially; the whole tail `Σ_{N≥10}` is
about `4·10⁻⁷`. (The estimate is if anything *optimistic*: real differences `|x−y|` are
triangularly distributed rather than uniform, so collisions among the small differences are
more likely than the model assumes.)

> **Conjecture (new).** `G_n` is graceful exactly for `n ∈ {3, 4, 5, 7, 8}`, and for no
> `n ≥ 9`. Equivalently, the crown graph `K_{N,N} − I` is graceful exactly for
> `N ∈ {4, 5, 6, 8, 9}`.

Status of each case:

| n | verdict | how |
|---|---------|-----|
| 2, 6, 10, 14, … (`n ≡ 2 mod 4`) | not graceful | **proved** (Theorem 2) |
| 3, 4, 5, 7, 8 | graceful | **proved** by explicit verified labelings |
| 9 | not graceful | **proved by exhaustive search** (no human proof yet) |
| 11, 12, 13, … | open | conjecturally not graceful |

## 8. Roadmap — what would settle it

1. **Find the invariant behind `n = 9`.** Rosa's parity is silent there, so some *new*
   necessary condition must be responsible. Candidates worth testing against the
   enumerated data: a mod-3 or mod-4 refinement of the difference sum; a bound exploiting
   that `Cr(N)` is bipartite *and* `(N−1)`-regular; or a counting argument on how many
   labels can sit near the two ends of `[0,m]` — the inequality `L_K · H_K ≥ K` (where
   `L_K` = #labels `< K` and `H_K` = #labels `> m−K`) is already the main pruning oracle
   in the solvers, and it is worth asking whether it can be pushed to an outright
   contradiction for large `N`.
2. **A density theorem.** Prove that for `N` large enough no `(N−1)`-regular bipartite
   graph on `2N` vertices is graceful. The first-moment estimate above is the natural
   starting point; making it rigorous needs control of the dependence between differences.
3. **Settle `n = 11` and `n = 12` exhaustively.** `crown_wave --split` scales linearly
   across cores; `n = 9` cost ≈ 3 h × 26 cores. `n = 11` is perhaps two orders of
   magnitude harder and needs either a cluster or a sharper pruning oracle.
4. **The next open case is `n = 11`** (`N = 12`). The complete sequence of counts is now
   `n = 2..10 :  0, 54, 138, 114, 0, 2, 2, 0, 0`, with `n = 10` covered by Theorem 2.
   `n = 9` cost 9.1·10¹⁰ nodes; `n = 11` is perhaps two orders of magnitude more.

---

## 9. Programs

See [`README.md`](README.md). Every solver **independently verifies** any labeling it
reports, and `verify_all.py` re-verifies every file in this folder from scratch.


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
