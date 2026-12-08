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


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
