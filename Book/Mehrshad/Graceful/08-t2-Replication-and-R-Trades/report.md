هدف این بخش انتقال یک برچسب‌گذاری معتبر به هسته‌های چنددوری است. شرط گواهی و ترتیب مؤلفه‌ها جزء فرض‌های اثبات است. این روش‌ها به‌تنهایی هر افراز دلخواه n را حل نمی‌کنند.

## متن کامل اثبات: PROOFS_R_trades

# Parameter-uniform core trades for the R family

Date: 2026-11-12. This document proves why a finite core certificate here gives a formula for **all** positive m,k. It does not extrapolate from testing finitely many m,k.

## 1. The fixed-label-set transfer lemma

Let n=4h+2>=6, r=n/2. In R's canonical C indexing divide C into

    I_low={h+1,...,h+r},
    I_high={0,...,h} union {n-h,...,n-1}.

Both sets have r vertices. Use R's B,C labels at m=k=1, so B=[0,n-1]. Suppose a 2-regular bipartite graph F on these particular labeled vertices has core differences exactly

    J_low=[r+1,r+n],
    J_high=[2n+1,3n],

each once. It need not be the single cycle used to derive R.

Keep this adjacency F, and use R's label **sets** and the same vertex index correspondence for arbitrary positive m,k. Then the result is a graceful labeling of Ala(m,F,k).

Proof. Every low C label increases by r(k-1) from its k=1 value; every high C label increases by n(k-1). B labels remain unchanged.

At k=1, no edge from a low C can have a difference in J_high, since its largest possible difference is (7r-1)/2 < 4r+1=2n+1. No edge from a high C can have a difference in J_low, since its smallest possible difference is (7r+3)/2>3r=r+n. Therefore all J_low values belong to the low group and all J_high values to the high group.

For arbitrary k the two core groups give, each exactly once,

    J_low+r(k-1)=[rk+1,rk+n],
    J_high+n(k-1)=[(k+1)n+1,(k+2)n].

The outer complete bipartite edge sets depend only on the vertex-label sets, not on F. As in the R proof, C_low-D gives [1,rk], C_high-D gives [rk+n+1,(k+1)n], and A-B gives [(k+2)n+1,q]. All five intervals partition [1,q]. Injectivity and range also depend only on R's vertex-label sets, so the original R proof applies verbatim. This proves the transfer lemma for every m,k, not only those used in tests.

## 2. The explicit formula certificate

For a desired canonical union of cycles, each row of R_TRADE_FORMULAS.md provides two permutations p_B,p_C of [0,n-1]. Set

    f(b_i)=p_B(i),
    f(c_i)=R_C(p_C(i); n,k),
    f(a_j)=(k+3+j)n,
    f(d_l)=n+h+rl.

Here R_C is the explicit three-branch formula from REVIEW_FA.md. The desired cycle decomposition is in the row's `parts` field; on each component b_i is adjacent to c_i and c_(i+1 mod its half-length). Thus this is a finite table of parameter-uniform formulas, not a table of unrelated numerical labelings.

The JSON version is results/R_trade_formula_certificates.json. Each row can be checked with no search: construct its n+n vertex core, check that p_B,p_C are permutations, and compute its 2n differences at k=1. A successful check verifies the hypothesis of Section 1 for all m,k.

`trade_formulas.py` converts the edge certificates to canonical cycle orders. During the traversal b_i-c_i-b_(i+1), shifting the stored C order by one gives the convention b_i~c_i,c_(i+1). Components are then sorted by length. The final check uses the independent graph builder in general_t2.py, so an order or shift mistake is detected directly on the requested graph.

## 3. Complete results for fixed n=10 and n=14

There are 12 partitions of 10 into integers >=2 and 34 partitions of 14 into integers >=2. The certificate table contains all of them, one checked row per partition.

**Theorem (finite core certificates, unbounded m,k).** For n=10 or n=14, for every simple 2-regular bipartite core G with n vertices on each side, and for every m,k>=1, Ala(m,G,k) is graceful. Its explicit labeling is given by Section 2 using the row for G's cycle partition.

Proof. Every such G is a disjoint union of even cycles, so its half-lengths give one of the listed partitions. The row's checked core differences establish Section 1. Transport the labeling from the canonical cycle orders to any given G by traversing its components. Section 1 then proves the formula for every m,k. The finite certificates are part of this proof and are checked by verify_trade_certificates.py.

For n=6 the same R sets cover partitions (6), (2,4), and (2,2,2), but not (3,3). The lack of a row for (3,3) is only a restriction of these label sets. A graceful labeling of Ala(1,2C6,1) was found and independently checked earlier; no graph non-gracefulness is inferred.

## 4. Further infinite consequences

Every construction in Section 2 has the same alpha orientation and the same C-B gap as R. Consequently the odd-replication lemma of PROOFS_replication.md applies.

For any core G of half-size 10 or 14 and any odd positive s, Ala(m,sG,k) is graceful for all m,k>=1, with the formula obtained by composing the certificate row with odd replication. This includes mixtures of cycle lengths and is strictly broader than identical-cycle corollaries. The ratio of multiplicities in sG is fixed by G; arbitrary mixtures at arbitrary n are still not covered.

## 5. Honest status of the computational work

The search at n=10 found every partition before its ten-second observation limit; its exhaustive traversal was not finished, but completeness of the **partition coverage** follows from the verified 12 rows. At n=14 an initial incomplete run found 31 of 34 partitions; targeted searches found the remaining three, and all 34 rows were then verified. Exhausting every possible labeling is unnecessary for this positive theorem.

None of this proves a general induction in n. In particular the tempting conjecture that R's fixed sets cover every core whenever n=2 mod4 and n>=10 is unproved. It is recorded as a research conjecture only.

## 6. A smaller parameter-free construction problem

The R transfer problem for n=2r, r odd, can be stated without m,k. Label B by b=0,...,2r-1. Color the C vertices low/high with r vertices of each color, and give each color its own bijection u=0,...,r-1. For both colors separately require the 2r numbers

    (3r+1)/2 + u(c) - b(b)

on its incident edges to be exactly 1,...,2r.

A solution yields R's labels on C by

    f(C_low)=rk+(3r+1)/2+u,
    f(C_high)=2rk+(7r+1)/2+u.

The low and high core intervals are precisely the two required intervals from Section 1; all other labels are R's usual formulas. Thus solving this finite normalized problem once for the cycle partition proves the formula for all m,k. The original R search's C index ordering is just one way of assigning u to each color.

Research conjecture, **not proved**: every cycle partition of 2r admits this normalized realization for odd r>=5. At r=3 the partition (3,3) is a verified exception to this particular template. The n=10 and n=14 certificate tables establish only r=5 and r=7. The next useful action is to look for local cycle-length extension/merging operations on this normalized problem; adding more arbitrary m,k samples would not advance that proof.


## متن کامل اثبات: R_TRADE_FORMULAS

# Core-trade formulas from the R label sets

Every row is a formula valid for all positive m,k, with fixed n and core partition. It is NOT a formula for arbitrary n.

| n | cycle half-lengths | B index order | C index order |
|---|---|---|---|
|6|2+2+2|0 1 2 4 3 5|3 0 4 1 5 2|
|6|6|0 3 5 2 4 1|3 0 2 5 4 1|
|6|2+4|3 4 0 5 2 1|4 2 3 0 5 1|
|10|3+7|5 8 9 0 1 2 3 7 6 4|9 3 8 5 0 1 4 2 7 6|
|10|10|0 1 9 8 5 3 2 7 6 4|5 1 9 8 3 0 4 2 7 6|
|10|2+4+4|2 3 0 7 6 4 1 5 8 9|4 1 5 2 7 6 9 0 3 8|
|10|2+2+6|0 3 2 5 1 7 6 4 8 9|5 1 4 0 9 2 7 6 3 8|
|10|4+6|3 4 6 7 0 1 9 8 5 2|2 0 6 7 5 1 9 8 3 4|
|10|5+5|0 7 6 2 5 1 3 4 8 9|5 2 7 6 4 9 0 1 3 8|
|10|2+8|0 3 1 7 6 4 5 2 8 9|5 1 9 2 7 3 6 0 4 8|
|10|3+3+4|0 1 2 3 7 6 4 8 9 5|5 0 1 3 2 7 6 4 8 9|
|10|2+3+5|0 1 3 8 9 2 4 5 6 7|5 0 9 4 8 2 1 6 3 7|
|10|2+2+2+4|3 4 6 7 8 9 0 5 2 1|6 4 7 2 8 3 5 0 9 1|
|10|2+2+2+2+2|0 1 2 4 3 5 6 7 8 9|5 0 6 1 9 4 7 2 8 3|
|10|2+2+3+3|0 5 2 3 1 7 6 4 8 9|5 1 6 4 9 2 7 8 0 3|
|14|14|0 2 10 9 8 13 12 11 7 1 4 3 6 5|7 2 3 10 9 12 11 4 1 0 13 6 5 8|
|14|6+8|0 1 4 3 6 5 2 10 9 8 7 11 12 13|7 2 0 6 5 8 12 3 10 9 13 1 4 11|
|14|4+10|7 11 12 13 0 2 8 9 10 1 4 3 6 5|12 1 4 11 7 0 13 9 10 3 2 6 5 8|
|14|4+5+5|7 11 12 13 0 2 4 6 5 1 3 10 9 8|12 1 4 11 7 2 6 5 8 13 0 3 10 9|
|14|4+4+6|3 10 9 8 7 11 12 13 0 1 2 4 6 5|13 3 10 9 12 1 4 11 7 0 2 6 5 8|
|14|5+9|0 2 4 6 5 1 3 13 12 11 7 8 9 10|7 0 6 5 8 3 2 12 11 4 1 13 9 10|
|14|3+11|3 5 6 0 2 10 9 8 13 12 11 7 1 4|6 5 8 7 2 3 10 9 12 11 4 1 0 13|
|14|3+3+8|0 1 4 3 5 6 2 10 9 8 7 11 12 13|7 2 0 6 5 8 12 3 10 9 13 1 4 11|
|14|3+4+7|3 5 6 7 11 12 13 0 2 8 9 10 1 4|6 5 8 12 1 4 11 7 0 13 9 10 3 2|
|14|3+5+6|3 5 6 0 8 9 10 4 1 11 12 13 7 2|6 5 8 7 0 9 10 3 2 1 4 11 12 13|
|14|2+3+9|0 4 3 5 6 1 10 9 8 7 13 12 11 2|7 2 6 5 8 13 3 10 9 0 12 11 4 1|
|14|2+12|5 6 0 2 10 9 8 13 12 11 7 1 4 3|8 6 7 2 3 10 9 12 11 4 1 0 13 5|
|14|2+4+8|5 6 0 1 4 3 2 10 9 8 7 11 12 13|8 6 7 2 0 5 12 3 10 9 13 1 4 11|
|14|2+6+6|5 6 0 8 9 10 4 3 1 11 12 13 7 2|8 6 7 0 9 10 3 5 2 1 4 11 12 13|
|14|7+7|0 11 12 13 7 3 4 1 2 6 5 10 9 8|7 1 4 11 12 5 6 13 2 0 8 3 10 9|
|14|2+5+7|0 4 2 3 10 9 8 1 11 12 13 7 5 6|7 0 13 6 3 10 9 2 1 4 11 12 5 8|
|14|2+2+4+6|0 3 4 7 1 8 9 10 2 5 6 11 12 13|7 2 13 5 3 0 9 10 12 6 8 1 4 11|
|14|2+2+10|0 1 3 4 2 5 6 7 11 12 13 8 9 10|7 0 13 6 3 2 8 5 1 4 11 12 9 10|
|14|2+4+4+4|0 6 1 5 4 7 2 8 9 10 3 11 12 13|8 7 13 2 6 5 3 0 9 10 12 1 4 11|
|14|2+3+4+5|1 2 0 5 6 4 11 12 13 3 10 9 8 7|13 2 8 7 5 12 1 4 11 6 3 10 9 0|
|14|2+2+2+8|0 1 3 6 4 7 2 11 12 13 8 9 10 5|7 0 13 8 6 5 2 1 4 11 12 9 10 3|
|14|2+2+5+5|0 4 3 7 1 5 10 9 8 2 11 12 13 6|7 2 6 5 13 0 3 10 9 8 1 4 11 12|
|14|2+2+3+7|1 3 5 7 0 2 6 4 11 12 13 8 9 10|13 0 6 5 8 7 2 3 1 4 11 12 9 10|
|14|3+3+4+4|0 3 6 4 5 7 1 8 9 10 2 11 12 13|8 7 13 5 2 6 3 0 9 10 12 1 4 11|
|14|2+3+3+6|1 8 4 12 13 5 11 7 0 10 9 6 3 2|13 0 12 4 11 5 1 6 7 3 10 9 8 2|
|14|3+3+3+5|0 8 2 4 12 13 5 11 7 1 3 6 9 10|7 0 13 12 4 11 5 1 6 3 2 8 9 10|
|14|2+2+2+4+4|0 1 4 5 7 11 2 13 12 8 3 10 9 6|7 2 5 0 6 1 13 12 11 4 8 3 10 9|
|14|2+2+3+3+4|0 4 1 8 3 11 7 5 12 13 2 10 9 6|7 2 13 0 5 1 6 12 4 11 8 3 10 9|
|14|2+2+2+3+5|0 3 2 11 6 7 4 10 9 1 8 13 12 5|7 2 6 1 8 5 9 3 10 13 0 12 11 4|
|14|2+3+3+3+3|4 11 0 2 1 3 10 9 5 12 13 6 8 7|6 1 7 2 13 9 3 10 12 4 11 8 5 0|
|14|2+2+2+2+6|0 5 1 7 2 8 6 12 3 11 13 4 9 10|7 0 8 2 13 6 5 4 3 1 11 12 9 10|
|14|2+2+2+2+2+2+2|0 11 1 3 2 4 5 6 7 8 9 10 12 13|7 0 8 1 13 6 9 2 12 5 10 3 11 4|
|14|2+2+2+2+2+4|0 7 3 11 4 8 5 6 12 13 1 9 10 2|8 7 1 0 12 5 6 2 11 4 13 9 10 3|
|14|2+2+2+2+3+3|0 7 1 8 2 5 6 13 3 10 9 4 11 12|7 2 13 0 8 6 12 11 9 3 10 5 1 4|

Use f(A), f(D) from R, f(b_i)=B_indices[i], and f(c_i)=R_C(C_indices[i]; n,k). R_C is the three-branch formula in REVIEW_FA.md.

Validation: 49 certificates, 6272 complete independent integer graph checks. The mathematical parameter extension is proved in PROOFS_R_trades.md.

## متن کامل اثبات: PROOFS_replication

# Replication lemmas for Ala(m,G,k), t=2

Date: 2026-11-12. These results are sufficient constructions, not a classification of all 2-regular cores. Vertex indices are zero-based. A proof below is distinct from the finite checks in results/replication_validation.json.

## 1. A modular-half permutation

Let s=2h+1 be odd, and put

    psi(a) = a/2                  if a is even,
             (a+s)/2             if a is odd,       0 <= a < s.

Then psi permutes 0,...,s-1. Both multisets

    {a-psi(a)} and {((a+1) mod s)-psi(a)}

are exactly {-h,...,h}. For the first, even a give 0,...,h and odd a give -h,...,-1. For the second, add one to all the first values except the value h at a=s-1; that value becomes -h. All assertions follow, including s=1.

## 2. Core-pair lifting to graceful Ala labels

Let G have n vertices in each side B,C, n even. Suppose beta:B->[0,n-1] and gamma:C->[0,n-1] are bijections such that the signed quantities

    2 gamma(c) - beta(b),      bc in E(G),

are exactly the integers in [-n/2,3n/2-1], each once.

For every m>=1 and every positive even k, set X=kn+1+n/2 and

    f(b) = beta(b),
    f(c) = X+2 gamma(c),
    f(a_j) = (k+3+j)n,                         0<=j<m,
    f(d_(2l+e)) = X-1-e-2nl,                  0<=l<k/2, e=0,1.

This is graceful for Ala(m,G,k).

Proof of distinct vertex labels: B=[0,n-1]. The smallest D label is 5n/2-1>n-1, all D labels are below X, and C starts at X. The largest C label is (k+5/2)n-1, strictly below the smallest A label (k+3)n. Within D the pairs for different l have disjoint ranges; every other layer is injectively labeled. The largest label is q=n(m+k+2).

Proof of edge labels: C-D differences are 2 gamma(c)+1+e+2nl, exactly [1,kn]. The core differences are positive and are X+[-n/2,3n/2-1]=[kn+1,(k+2)n]. Each a_j contributes [(k+2+j)n+1,(k+3+j)n], and these intervals tile [(k+2)n+1,q]. Thus every edge label 1,...,q occurs once.

Reversing the four layers extends the conclusion to positive even m and arbitrary positive k. On each indexed cycle b_i~c_i,c_(i+1), the reversal also replaces i by -i mod its own half-length; it does not assume a global cycle.

## 3. Equal-size interleaving of core pairs

Suppose G_0,...,G_(s-1) each have r vertices per side and each admit a pair (beta_a,gamma_a) as in Section 2, with the same r. They need not be isomorphic. On their disjoint union put

    beta'(b_(a,i)) = s beta_a(b_i)+a,
    gamma'(c_(a,j)) = s gamma_a(c_j)+a.

These are permutations of [0,sr-1]. On component a,

    2 gamma'(c)-beta'(b) = s(2 gamma_a(c)-beta_a(b))+a.

Across a=0,...,s-1 these values cover every residue modulo s exactly once for every original difference in [-r/2,3r/2-1]. They therefore form [-sr/2,3sr/2-1]. This proves the new core pair, with no numerical assumptions.

In particular any number s of disjoint identical cores with a pair admits a pair. This lemma uses interleaved labels; concatenating the label intervals component by component is not equivalent.

## 4. Explicit local pairs for every even r

Here G=C_(2r), b_i~c_i,c_(i+1 mod r), and r>=2 is even.

### 4.1 r=4u

Take gamma(i)=i and define beta by

    beta(i)=2(3u-2-i)                 for u-1 <= i <= 3u-2,
    beta(i)=2(u-2-i)+1               for 0 <= i <= u-2,
    beta(i)=2(5u-2-i)+1              for 3u-1 <= i <= 4u-2,
    beta(r-1)=2u-1.

Empty ranges are omitted. The first range gives every even beta value 0,...,4u-2. The other three give every odd value 1,...,4u-1. Hence beta is a permutation.

For the first range the two core quantities are 4i-6u+4 and that value plus two; together they give all evens in [-2u,6u-2]. The next range gives odds [-2u+3,2u-3], the third gives odds [2u-1,6u-3], and the last vertex gives 6u-1 and -2u+1. These are all odds in [-2u+1,6u-1]. Thus the total interval is [-r/2,3r/2-1]. This is the existing S local pair, stated here to make the construction self-contained.

### 4.2 r=2v with v=2u+1 odd (including r=2)

Use psi from Section 1 on [0,v-1], and set

    beta0(2a+b)=v b+psi(a),      b in {0,1}.

This is a permutation. On a cycle edge from i=2a+b to j=i+e mod r, e=0,1, write rho=(b+e) mod2 and epsilon=[b+e>=2]. Then

    j-2 beta0(i)
      =rho+2( ((a+epsilon) mod v)-psi(a)-v b ).

For fixed b,rho, varying a gives [-u,u]-vb in the parentheses by Section 1. The two b-values tile [-u-v,u]; both rho-values then give the complete interval

    [1-3r/2,r/2].

Now reflect and swap the sides of the cycle:

    beta(i)=(-i mod r),
    gamma(j)=beta0(-j mod r).

The new quantity 2gamma(j)-beta(i) on an edge is the negative of an old quantity on a corresponding edge. Its interval is therefore [-r/2,3r/2-1], as required. This is a direct proof, not an extrapolation of small r.

### Corollary A: arbitrarily many identical cycles of length divisible by four

Let r>=2 be even, s>=1, sr>=3, and G be s disjoint copies of C_(2r). For every m,k>=1 with m even or k even, Ala(m,G,k) is graceful.

The formulas are Sections 4, 3, and 2 in that order. In component-major indexing, the labels of B and C use beta'(a,i)=s beta(i)+a and gamma'(a,i)=s gamma(i)+a. Every vertex label is thus given explicitly from m,k,r,s,a,i. This is an infinite family with unrestricted replication count, not a finite computational certificate.

## 5. Odd replication of an alpha seed with a gap

Let f be a graceful labeling of Ala(m,G,k), where G is any 2-regular bipartite core with n vertices per side. Require:

1. max f(B union D) < min f(A union C) (the indicated alpha orientation);
2. max f(A)=q=n(m+k+2);
3. min f(C)-max f(B)>=2.

For any odd s=2h+1, replace G by s disjoint copies of G, keeping the same m A-vertices and k D-vertices. Let a index the copies and use psi from Section 1. Define

    F(a_j) = s f(a_j),
    F(d_l) = s f(d_l)+h,
    F(b_(a,i)) = s f(b_i)+psi(a),
    F(c_(a,i)) = s f(c_i)+a-h.

Then F is a graceful alpha labeling of Ala(m,sG,k), with q'=sq. The construction preserves the three hypotheses, so it can be iterated.

### Proof: exact edge intervals

For an old edge of difference d, its s counterparts have differences:

    A-B: sd-psi(a),
    C-D: sd+a-2h,
    B-C: sd+a-psi(a)-h.

Each of the three lists is exactly [s(d-1)+1,sd]: for B-C apply Section 1. All are positive. Since the old d run exactly once over 1,...,q, the new lists partition 1,...,sq.

### Proof: injectivity (essential, separate from edge differences)

Within each B block the s residues psi(a) are all distinct. Distinct old B labels have disjoint blocks [sb,sb+s-1]. Old D labels give points sd+h in their own integer blocks, disjoint from B and other D because the original labels were distinct.

Each old C label gives an interval [sc-h,sc+h] of length s. Intervals for distinct old C labels are disjoint because the centres differ by at least s. Old A labels are points sa; since their old labels differ from every C label, they do not lie in these intervals.

Across the two alpha classes, an original A-B gap of at least one becomes at least 1, an A-D gap becomes at least s-h, and a C-D gap becomes at least s-2h=1. The separately assumed C-B gap of at least two becomes at least 2s-h-(s-1)=h+2>0. Thus every new high-class label exceeds every new low-class label. All vertex labels are distinct.

The minimum is nonnegative: B is nonnegative, D is at least h, A is at least s, and C is at least s-h. Original C labels are at most q-1 because q lies in A; hence F(C)<=s(q-1)+h<=sq. B and D are also at most sq and A reaches sq. This proves the required range.

Finally, the A maximum stays sq and the new C-B gap is at least h+2>=2, proving preservation of the hypotheses.

### Why the gap cannot silently be dropped

A naive replication argument checks only the edge intervals. If some old C label is exactly one greater than an old B label, the new C block [sc-h,sc+h] overlaps the new B block [sb,sb+s-1] when s>=3. Their labels collide even if those two vertices are in different copies and not adjacent. Hypothesis 3 prevents precisely this error. No result here asserts a replication theorem without it.

### Corollary B: odd numbers of identical cycles of length 4 modulo 8

Let r=4u+2>=6 and let s be any odd positive integer. For G=s C_(2r), Ala(m,G,k) is graceful for **every** m,k>=1.

Use the R seed from REVIEW_FA.md Section 4 (the original construction was in mehrshad/Graceful_Ala/constructions.h), then Section 5. In the R seed B=[0,r-1], D lies below C, A lies above C, max A=q, and

    min C-max B = u+2+(r/2)(k-1) >=2.

Thus every hypothesis is proved algebraically. The displayed formulas of Section 5 composed with R give all labels. For example, r=6,s=3 covers three disjoint C12 cores, for all m,k, including both odd.

## 6. Extension in m and computational seeds

If a graceful seed for Ala(1,G,k) has B=[0,n-1] as a set and A={n(k+3)}, replace A by labels

    (k+3+j)n, 0<=j<m.

The new A-B edges fill consecutive new n-blocks above the old maximum and no old label changes. This proves gracefulness for all positive m.

If such a seed also satisfies the three hypotheses of Section 5, odd replication leaves its B labels as the entire interval [0,sn-1], because sb+psi(a) enumerates that interval. Therefore the replicated seed can again be extended to **every** m. This turns a finite independently verified seed for one core and fixed k into an infinite family indexed by odd s and arbitrary m. It still does not replace a general formula in the original core lengths or in k.

## 7. What is not proved

No necessary-and-sufficient classification for arbitrary lists of different cycle lengths is claimed. Odd half-length components, even multiplicities in Corollary B when m,k are both odd, and many mixed cores remain outside these two corollaries. Even the general single-cycle classification still has open cases from the prior report. The active goal remains unfulfilled.


## متن کامل اثبات: PROOFS_mixed_replication

# Heterogeneous odd replication and an auxiliary C4 seed

Date: 2026-11-12. This extends PROOFS_replication.md. The full arbitrary-core classification remains open.

## 1. Heterogeneous replication theorem

Fix m,k,n. Let G_0,...,G_(s-1) be 2-regular bipartite graphs with n vertices per side, where s=2h+1 is odd. They may have different cycle partitions. Suppose each Ala(m,G_a,k) has a graceful seed labeling f_a satisfying:

- the A-labels and D-labels are identical across all seeds, vertex by vertex;
- the B-label sets are identical across seeds, and so are the C-label sets;
- every label on A union C exceeds every label on B union D;
- q=n(m+k+2) occurs in A;
- min f_a(C)-max f_a(B)>=2.

Let psi(a)=a/2 for even a and (a+s)/2 for odd a. On the disjoint union G=G_0 union ... union G_(s-1), keeping common outer A,D, define

    F(A_j)=s f_0(A_j),
    F(D_l)=s f_0(D_l)+h,
    F(B_(a,i))=s f_a(B_i)+psi(a),
    F(C_(a,j))=s f_a(C_j)+a-h.

This is a graceful labeling of Ala(m,G,k).

### Proof of the edge-label assertion

The old A-B difference sets agree for all seeds because A labels and the B set agree; the C-D difference sets agree for the same reason. Their complement in [1,q], namely the core difference set, therefore agrees too. Each old difference d belongs to one and the same edge category in every seed and occurs once per seed.

For fixed d, as a varies its new differences are respectively

    sd-psi(a)                  for A-B,
    sd+a-2h                    for C-D,
    sd+a-psi(a)-h               for the core.

Each list is [s(d-1)+1,sd], once each, using the modular-half lemma. Consequently all edges partition [1,sq]. This argument matches edges by their **difference value**, not by a common graph adjacency; that is why the seed graphs can be different.

### Proof of injectivity and range

For each old B value b all copies use [sb,sb+s-1], because psi is a permutation. For each old C value c all copies use [sc-h,sc+h]. Distinct values within either seed set produce disjoint such intervals. The common D labels give points sd+h in integer blocks disjoint from B blocks because original B and D labels differ; the common A labels give points sa outside the C intervals because original A and C labels differ.

Across classes the same estimates as in the homogeneous replication proof apply: A-B gaps are at least 1, A-D gaps at least s-h, C-D gaps at least s-2h=1, and C-B gaps at least 2s-h-(s-1)=h+2. This controls collisions even between vertices belonging to different seed graphs. All labels are nonnegative and at most sq, since q is in A and all old C values are at most q-1. The A maximum is sq. This finishes the proof.

## 2. Consequence for arbitrary mixtures of the verified blocks

The core-trade formulas for fixed n use identical R label sets on all four layers; only the correspondence between vertices and values changes. All hypotheses above therefore hold for any selection of these seeds at the same m,k.

For every odd s, any disjoint union of s **arbitrarily chosen** half-size-10 cores is graceful after adding the common outer layers, for all m,k>=1. The same statement holds for half-size-14 blocks. The seed cores need not be identical and their cycle multiplicities need not have fixed ratios.

The formula is the displayed formula in Section 1, with each block using its own verified row from R_TRADE_FORMULAS.md. This does not cover a partition that cannot be grouped into such equal-size blocks, and does not prove all arbitrary n.

## 3. An auxiliary n=2 seed and every odd number of C4 components

Although the original Ala definition requires n>t=2, an n=2 graph is a valid **auxiliary graph** for proving a construction whose final n is greater than two. Here the core is K_(2,2)=C4. For any positive m,k define

    f(B_0)=0, f(B_1)=1,
    f(C_0)=2k+4, f(C_1)=k+2,
    f(D_l)=l+2,                   0<=l<k,
    f(A_j)=2(k+3+j),             0<=j<m.

These labels are distinct. The edge differences are:

    C_1-D: [1,k],
    core at C_1: {k+1,k+2},
    C_0-D: [k+3,2k+2],
    core at C_0: {2k+3,2k+4},
    A-B: [2k+5,2(m+k+2)].

Thus the auxiliary labeling is graceful, has the required alpha orientation, has maximum q in A, and has C-B gap k+1>=2.

For any odd s>=3, apply Section 1 to s copies. The final core consists of s disjoint C4 components and has n=2s>=6. The explicit labels are

    F(A_j)=2s(k+3+j),
    F(D_l)=s(l+2)+(s-1)/2,
    F(B_(a,0))=psi(a),
    F(B_(a,1))=s+psi(a),
    F(C_(a,0))=s(2k+4)+a-(s-1)/2,
    F(C_(a,1))=s(k+2)+a-(s-1)/2.

All m,k are arbitrary positive integers. This was excluded by the unnecessarily strong r>=6 restriction in the earlier corollary, which treated only n=2r seeds that already met the original definition. It is a genuine extension of the available construction, justified by the displayed auxiliary proof.

For even numbers of C4 components, the earlier pair construction still covers m or k even. The both-odd outer-layer case with an even number of C4 components is not settled by this theorem.

## 4. Verification and implementation

mixed_replication.py implements the formulas and rejects seeds whose common-label-set or alpha/gap premises fail. results/mixed_replication_validation.json records 960 C4-family checks and 300 heterogeneous-core checks. These checks support implementation correctness; the parameter-uniform proof is the argument above.


## متن کامل اثبات: PROOFS_hybrid_R

# A second parameter-free core problem: consecutive low C, step-two high C

Date: 2026-11-14. This is a conditional, parameter-uniform construction for n=2r, r odd. It gives a second route alongside the fixed R sets. Existence of the required core assignment for every cycle partition and every r has **not** been proved.

Let r=2h+1>=1 and put K=(3r+1)/2, T=(3r+3)/2, H=3r+1. Label B bijectively by b=0,...,2r-1. Color C low/high, r vertices each, and label u=0,...,r-1 bijectively within each color. Require the signed quantities on core edges to be, once each,

    low: K+u-b in L_r = [1,T-1] union {T+2a+1:0<=a<h},
    high: H+2u-b in J_r = {T+2a:0<=a<h} union [T+r-1,4r].

Both target sets have 2r distinct positive integers. For any m,k>=1 define

    f(B)=b,
    f(C_low)=rk+K+u,
    f(C_high)=2rk+H+2u,
    f(D_l)=2r+h+rl,                 0<=l<k,
    f(A_j)=2r(k+3+j),               0<=j<m.

## Vertex labels

All D labels exceed all B labels; their smallest gap is (r+1)/2. The smallest low C label is one larger than the greatest D label. All high C labels exceed all low C labels. The largest high C label is 2rk+5r-1, while A starts at 2rk+6r. Thus all vertices are distinct and in [0,q], q=2r(m+k+2), attained in A. The C-B gap is at least (r+3)/2>=2. The resulting labeling has the alpha orientation required by the odd lifts.

## CD intervals and holes

Low C labels are consecutive and D labels have step r, so their differences tile [1,rk]. For high C, write S=rk+T and reverse the D index. Its differences are

    S+rj+2u,       0<=j<k, 0<=u<r.

Since r=2h+1, the values 2u with u<=h are the even residues 0,2,...,r-1. The remaining values are r plus the odd residues 1,3,...,r-2. Consequently the high CD differences are exactly

    [S,S+rk+r-2]

with the following disjoint holes:

    start holes: S+2a+1,            0<=a<h,
    end holes:   S+rk+2a,           0<=a<h.

This is a direct residue calculation and holds at k=1; when h=0 both hole sets are empty.

## Core and AB completion

The low core edges give rk+L_r. These fill [rk+1,S-1] and exactly the start holes. The high core edges give 2rk+J_r. These fill exactly the end holes and then [2rk+T+r-1,2rk+4r], the interval above the greatest high CD difference. Thus core and CD together tile [1,2rk+4r], once each.

The complete AB joins give [2rk+4r+1,q], because B is a permutation of [0,2r-1] and A labels are spaced by 2r. This proves gracefulness for every positive m,k.

## Relation to the new n=6 formula and current evidence

For r=3, the assignment behind PROOFS_n6_all_cores.md is one certificate for the partition (3,3). Unlike the old fixed R sets, this template contains that two-C6 case. The exhaustive r=3 scan also contains (6) and (2,4), while it omits (2,2,2); the latter graph is nevertheless covered by the old R construction. Thus neither template alone should be assumed universal.

The r=5 scan completed and contains all 12 cycle partitions of n=10. The bounded r=7 scan contains 32 partitions; its missing rows are not negative results. All available assignments were converted to canonical B,C permutations in results/hybrid_R_formula_certificates.json. hybrid_R_formulas.verify_certificate checks the colored target sets without search; the theorem above then supplies every m,k. Whole-graph checks are supplementary and recorded in results/hybrid_R_formula_validation.json.

The useful remaining question is a construction or an induction in r for these colored, parameter-free target sets, perhaps in combination with the old R sets. Additional arbitrary m,k samples cannot establish that missing existence theorem.


## راهنمای منابع

متن‌های این بخش از فایل‌های پژوهشی موجود گردآوری شده‌اند. منبع قابل ویرایش هر اثبات در پوشهٔ sources همراه همین گزارش است. ترتیب زمانیِ جمله‌های وضعیت با جدول گزارش نهایی تطبیق داده شود. متن‌های انگلیسی در پیوست، با زبان اصلی حفظ شده‌اند.
