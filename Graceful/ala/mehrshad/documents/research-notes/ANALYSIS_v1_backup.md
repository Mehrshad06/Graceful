# Gracefulness of the crown-core Ala graph — analysis, proofs, and open problems
**author: mehrshad**

---

## خلاصه‌ی فارسی (Persian summary)

گرافی که در این پروژه بررسی می‌کنیم راس‌های آن به شکل

```
        A            (یک راس بالا،  درجه n)
   u_0 … u_{n-1}      (ردیف بالا)
   v_0 … v_{n-1}      (ردیف پایین)
        B            (یک راس پایین، درجه n)
```

است. یال‌ها: A به همه‌ی u ها، B به همه‌ی v ها، و u_i به همه‌ی v_j هایی که i≠j (یعنی
K_{n,n} منهای یک تطابق کامل = «گراف تاجی/crown»). این گراف n-منتظم است، ‏2n+2 راس و
m = n²+n یال دارد.

**نکته‌ی مهم و تصحیح یک اشتباه:** مقاله‌ی `facts/Iliya Kaheni.pdf` (علائیان و کاهنی) فقط
حالت **هسته‌ی تطابق کامل** (t=1) را حل می‌کند، نه گراف ما. گراف ما هسته‌اش
K_{n,n} منهای تطابق است که **(n−1)-منتظم** است (t = n−1). بنابراین ساخت‌های آن مقاله
(قضایای ۳٫۱ و ۴٫۳) **روی گراف ما کار نمی‌کنند**؛ فقط شرط لازم رزا (Rosa) منتقل می‌شود.

نتایج ثابت‌شده:
* **برای n ≡ 2 (mod 4) گراف گریسفول نیست** (اثبات کامل با قضیه‌ی رزا، پایین‌تر).
* **برای n = 3, 4, 5 گراف گریسفول است** و همه‌ی جواب‌ها را شمردیم: به‌ترتیب 54، 138، 114
  (در پوشه‌ی `output/`).
* **n = 7 و n = 8 هم گریسفول‌اند** (جواب n=7 توسط یک همکار پیدا و اینجا مستقل **تأیید** شد —
  `found/n7.txt`؛ جواب n=8 هم پیدا شده). پس تا اینجا هر n با n ≢ 2 (mod 4) که بررسی شده
  گریسفول است: n = 3,4,5,7,8. جست‌وجوی محلی من برای n≥7 ضعیف بود و شکست خورد، ولی گراف
  **واقعاً گریسفول است** — یعنی شکست جست‌وجوی محلی صرفاً به‌خاطر سختی محاسباتی بود، نه نبودن جواب.
* حدس (که حالا شواهد قوی‌تری دارد): گراف دقیقاً وقتی گریسفول است که **n ≢ 2 (mod 4)**. برای
  همه‌ی n به‌جز رده‌ی 4k+2 هنوز اثبات کلی (ساخت عمومی) نداریم، ولی هیچ n ای هم که نقض کند
  پیدا نشده.

همچنین **یک قضیه‌ی ساختاری منفی ثابت کردیم:** هیچ برچسب‌گذاری گریسفولی وجود ندارد که در آن
تفاضل‌های تاج یک «کاشی‌کاری بازه‌ای» بسازند (یعنی یک لایه تصاعد حسابی با گام n باشد) — چون آن
وقت راس تنهای متصل به آن لایه فقط ۲ کلاس پیمانه‌ای می‌سازد ولی به همه‌ی n کلاس نیاز است
(مانع پیمانه‌ای/residue obstruction). این توضیح می‌دهد چرا جواب‌ها بی‌نظم‌اند، چرا فرمول بسته
پیدا نشده، و چرا مسئله از n=7 سخت می‌شود.

---

## 1. The graph precisely

Vertices: `A`, `u_0,…,u_{n-1}`, `v_0,…,v_{n-1}`, `B`  (total `2n+2`).

Edges:
* `A–u_i` for all `i`  (`n` edges),
* `B–v_j` for all `j`  (`n` edges),
* `u_i–v_j` for all `i ≠ j`  (`n(n-1)` edges)  — this central part is `K_{n,n}` minus a
  perfect matching, i.e. the **crown graph** `S_n^0`.

So `m = |E| = 2n + n(n-1) = n² + n = n(n+1)`, and every vertex has degree `n`
(the graph is **n-regular**).

A **graceful labeling** is an injection `f : V → {0,1,…,m}` such that the multiset of
edge differences `{ |f(x)−f(y)| : xy ∈ E }` equals `{1,2,…,m}`. Because there are exactly
`m` edges and each difference lies in `{1,…,m}`, gracefulness is equivalent to *all edge
differences being pairwise distinct*.

### Position in the Ala-graph family (and the correction)

In the notation of `facts/Iliya Kaheni.pdf`, `Ala(m,G_BC,v)` joins an outer class `A`
(size `m`) completely to `B`, keeps a `t`-regular bipartite `G_BC` between `B` and `C`,
and joins `C` completely to an outer class `D` (size `v`). Our graph is

> **`Ala(1, K_{n,n}−PM, 1)`  with central regularity `t = n−1`.**

The Kaheni–Alaeiyan paper only treats **`t = 1`** (a perfect-matching core). Its two
constructive theorems (Thm 3.1 and Thm 4.3) are specific to `t = 1` and **do not apply**
to our `t = n−1` graph. The only statement that transfers is Rosa's necessary condition,
used below.

---

## 2. WLOG reductions (used by the exhaustive search)

These are the lemmas already recorded in `facts/`, restated for completeness.

**Lemma A (0 and m are adjacent).** In any graceful labeling some vertex gets label `0`
and some vertex gets label `m`, and they are adjacent (the difference `m` can only be made
by the pair `{0,m}`).

**Lemma B (symmetry group).** `Aut(G_n) = S_n × Z_2`: the symmetric group `S_n` permutes
the index `i` simultaneously on `u_i` and `v_i`, and the `Z_2` is the top–bottom flip
`A↔B, u_i↔v_i`. `|Aut| = 2·n!`.

**Consequence (canonical anchors).** Combining Lemma A and the automorphisms, we may assume

```
A = 0 ,      u_0 = m ,      v_1 < v_2 < … < v_{n-1}.
```

Fixing `A=0, u_0=m` uses Lemma A plus the flip; the increasing condition on
`v_1,…,v_{n-1}` breaks the residual `S_{n-1}` (index permutations fixing `0`). The exact
counts `54 / 138 / 114` in `output/` are the numbers of graceful labelings in this
canonical form.

---

## 3. Proven results

### 3.1 Non-gracefulness for `n ≡ 2 (mod 4)`  — complete proof

**Theorem 1.** If `n ≡ 2 (mod 4)` then `G_n` is **not** graceful.

*Proof.* For even `n`, every vertex degree `n` is even and `G_n` is connected, so `G_n` is
**Eulerian**. Its size is `q = m = n(n+1)`. Writing `n = 4k+2`,

```
q = (4k+2)(4k+3) = 2·(2k+1)·(4k+3),
```

and since `2k+1` and `4k+3` are both odd, `q ≡ 2 (mod 4)`.

Rosa's parity condition (Rosa 1966; `facts/Rome1966.pdf`) states that an **Eulerian**
graceful graph must satisfy `q ≡ 0 or 3 (mod 4)`. [Reason: if graceful, the sum of edge
labels is `1+2+⋯+q = q(q+1)/2`. Modulo 2 each edge label `|f(x)−f(y)| ≡ f(x)+f(y)`, so the
sum `≡ Σ_v deg(v)·f(v) ≡ 0 (mod 2)` because all degrees are even. Hence `q(q+1)/2` is even,
forcing `q ≡ 0 or 3 (mod 4)`.]

Here `q ≡ 2 (mod 4)`, so `q(q+1)/2` is odd — a contradiction. Therefore `G_n` admits no
graceful labeling. ∎

This covers `n = 2, 6, 10, 14, …`. (For `n=2` the graph is `K_4` minus a perfect
matching plus apexes = the 6-vertex 2-regular… it is the 6-cycle-like graph; either way,
non-graceful.)

### 3.2 Gracefulness for `n = 3, 4, 5`  — by exhaustive enumeration

`../../solvers/enumerate_all.cpp` searches the full canonical space and finds **every** graceful
labeling:

| n | m = n²+n | # graceful labelings (canonical form) |
|---|----------|----------------------------------------|
| 3 | 12       | **54**  |
| 4 | 20       | **138** |
| 5 | 30       | **114** |

And single graceful labelings are known (verified) for **n = 7** (`found/n7.txt`) and
**n = 8**, confirming those graphs are graceful too.

All labelings are listed in `output/3.txt`, `output/4.txt`, `output/5.txt`, and each is
independently verified (differences are exactly `{1,…,m}`). Existence of ≥1 labeling proves
these graphs graceful. Example (`n=3`):

```
A=0   u = 12 1 11   v = 3 2 5   B = 8      →  differences = {1,…,12} ✓
```

---

## 4. Why a simple closed-form construction is hard (a genuine obstruction)

The natural idea (mirroring the Kaheni paper) is to make the dense crown tile a block of
consecutive differences and let the two apexes `A,B` mop up the rest. This **provably
cannot be done with the clean arithmetic-progression labeling**, for the following reason.

Suppose the `C`-layer takes the block of labels `{0,…,n-1}` (as a permutation `v_j=τ(j)`)
and the `B`-layer takes an arithmetic progression with common difference `n`
(forced, if the crown is to tile an interval): sorted `u = {c, c+n, …, c+(n-1)n}`. Then:

* For a fixed `i`, the crown edges from `u_i` produce the interval
  `[u_i−(n−1), u_i]` **minus the single "hole"** `u_i − v_i`
  (the missing partner `v_i`). Choosing the `u`-tops an AP of step `n` makes these
  `n` intervals tile a length-`n²` block, leaving exactly `n` holes.
* `B = m` gives `B–v_j = {m, m−1, …, m−n+1} = {n²+1,…,n²+n}` — the top block, cleanly.
* `A` must therefore realise **exactly the `n` holes** as `{ |A − u_i| : i }`.

**Obstruction.** An AP-step-`n` `u`-layer has **all `u_i` in one residue class mod `n`**.
Hence `|A − u_i| ≡ ±(A) (mod n)` takes at most **two** residues mod `n`. But the holes
`u_i − v_i` must, for the refill to tile the block, realise **all `n` residues** mod `n`
(one per index). For `n > 2` two residues cannot cover `n`, so **no such `A` exists**.

`../../solvers/construct_search.cpp` verifies this computationally: the structured family has **no**
member for any `n` (including `n=3,4,5`, which *are* graceful by other, "irregular"
labelings).

**The obstruction is symmetric (both layers).** One might hope to escape by putting the
"nice" structure on the other side. It does not help:

* If the `u`-layer is an AP-step-`n` (single residue), the apex `A` (joined to `u`) is
  rigid — proven above.
* If instead the `v`-layer is forced to an AP-step-`n` so that the crown tiles an interval
  *from the `v` side*, then the apex `B` (joined to `v`) becomes the rigid one, by the same
  residue count.

Either way one apex sees only a single-residue layer and can realise at most two residues
mod `n`, while the `n` holes require all `n`. Hence:

> **Proposition (no interval-tiling labeling).** For `n > 2`, `G_n` has **no** graceful
> labeling in which the `n(n-1)` crown differences form a union of `n` length-`n`
> intervals (equivalently, in which one layer is an arithmetic progression of step `n`).
> Every graceful labeling must place the crown differences in a genuinely **scattered**
> (non-interval) pattern.

**A partial escape that works only for small `n`.** With the *canonical* anchor `A = 0`
the `A`-edges equal the `u`-labels themselves, which are unconstrained — so we may take
`u = {n²+1, …, n²+n}` (the top `n` labels). These are `n` **consecutive** integers, hence
span **all** residues mod `n`, and the `A`-edges become exactly the top block
`{n²+1,…,n²+n}`. `../../solvers/solve_topu.cpp` searches this family:

| n | member of the "top-block `u`" family? |
|---|----------------------------------------|
| 3 | yes — `A=0, u={10,11,12}, v={3,5,8}, B=9` |
| 4 | yes — `A=0, u={17,18,19,20}, v={4,7,9,13}, B=6` |
| 5 | yes (needs a widened window) — `A=0, u={30,29,28,25,24}, v={2,16,9,11,23}, B=12` |
| 7 | **none found** (window ≤ 3 exhausted; larger windows time out) |

So the top-block family gives clean explicit labelings for `n = 3, 4, 5` but **breaks
down at `n = 7`**: consistent with the Proposition, the crown must scatter, and no small
structured window captures it.

**Interpretation.** Every graceful labeling of `G_n` must scatter the crown differences in
a genuinely non-arithmetic way. This is exactly what the enumerated solutions in `output/`
look like, and it is why both exhaustive backtracking and local search become hard already
at `n=7`. It also explains the structural difference from the `t=1` Kaheni graph, whose
*dense* parts were the two complete-bipartite blocks (with many apex vertices supplying
enough residue freedom), so a single permutation `π` sufficed there.

---

## 5. Computational status of the open cases

**`n = 7` and `n = 8` are graceful** — a collaborator found labelings; the `n=7` one is
**independently verified** here (`found/n7.txt`): with `A0=55, D0=6`,
`B=[0,16,2,4,28,38,26]`, `C=[56,41,7,49,48,40,12]` (circulant `t=6` convention), the 56
edge differences are exactly `{1,…,56}`.

My own solvers were simply **too weak** to find these:

* Exhaustive backtracking (`../../solvers/solve_one.cpp`, `enumerate_all --first`, `../../solvers/solve_topu.cpp`)
  explores tens of millions of nodes without completing `n=7` in the time given.
* Randomized local search (`anneal2/anneal3.cpp`, WalkSAT) plateaus at a small "defect"
  (cost 1) — but as the collaborator's labeling shows, that plateau reflects the
  **difficulty** of the dense search landscape, **not** non-existence. (A more capable
  search, e.g. a well-tuned difference-first backtracker, does find them.)

So the honest status is: these graphs *are* graceful, they are just computationally hard
to label by naive search. This matches the §4 result that every labeling must be
"scattered".

### Conjecture

> **Conjecture.** `G_n` is graceful **iff** `n ≢ 2 (mod 4)`.

Evidence *for*: gracefulness is proven/verified for `n ∈ {3,4,5,7,8}` (all `≢ 2 mod 4`);
the only proven obstruction (Rosa) is exactly `n ≡ 2 (mod 4)`, giving the non-graceful
`n ∈ {2,6,10,…}`; and no `n ≢ 2 (mod 4)` is known to fail. What is still missing is a
**general construction** (a formula valid for all `n ≢ 2 (mod 4)`) — the §4 obstruction
shows it cannot be a simple interval-tiling, so it will need a genuinely scattered design
(see §6).

---

## 6. What would settle it (roadmap)

1. **A construction for odd `n`.** By analogy with Thm 2.4 of the Kaheni paper (odd `n`
   is fully graceful for `t=1`), odd `n` is the most likely to admit a clean construction
   here too. The obstruction in §4 says the `u`-layer must use **≥3 residue classes mod n**;
   a promising ansatz is `u` = two or three interleaved APs (breaking the single-residue
   trap) with a compensating permutation on `v`.
2. **A construction for `n ≡ 0 (mod 4)`.** Mirror the role split used for `n ≡ 2`.
3. **Proving non-gracefulness beyond Rosa** (if the conjecture is false for some odd `n`):
   would need a new invariant, since Rosa's parity is vacuous for odd (non-Eulerian) `n`.
4. **Settling `n=7` exactly** by a dedicated, heavily-pruned exhaustive search
   (difference-first, with the residue structure of §4 as a pruning oracle) — the single
   most valuable next data point.

---

## 7. Files (see `README.md`)

`../../solvers/enumerate_all.cpp` (all labelings, verified counts), `../../solvers/solve_one.cpp` (one labeling,
exact), `../../solvers/anneal2.cpp`/`anneal3.cpp` (fast local search), `../../solvers/construct_search.cpp`
(the structured-family search proving the §4 obstruction), `../../solvers/solve_vfixed.cpp`
(the `v_j=j` reduction). Outputs for `n=3,4,5` are in `output/`.


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
