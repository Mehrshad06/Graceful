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


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
