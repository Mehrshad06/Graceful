# Uniform odd splitting with a linear seed-length bound

Date: 2026-11-14. This is an infinite sufficient construction, **not** a necessary-and-sufficient classification of all Ala graphs.

## Theorem

Let f be an eligible graceful seed Ala(m,G,k): max f(B union D)<min f(A union C), max f(A)=q, and min f(C)-max f(B)>=2. Let s>=21 be odd. For every base component of half-length r choose an arbitrary partition lambda of s into positive integers. There is an explicit, search-free construction replacing that component by components of half-lengths r*lambda_i, provided r>=L(s,lambda), where the integer L is calculated by partition_word below. A uniform sufficient bound is

    L(s,lambda) <= s+2(s-number_of_parts(lambda)) <= 3s-2.

Different base components choose independently. The outer parameters m,k are unchanged. Vertex formulas are those of PROOFS_odd_cycle_lifts.md, with the explicitly constructed admissible edge permutations below. Seven small residual rows and four seven-point permutations are the only finite data; no catalog depending on s or on the partition is searched at runtime.

## 1. Admissible permutations and additive permutations

Put h=(s-1)/2, psi(a)=a/2 for even a and (a+s)/2 for odd a. A permutation p of 0,...,s-1 is admissible when p(a)-psi(a) runs through -h,...,h.

Represent an additive permutation by a vector F on 0,...,s-1: F is a permutation and the sums i+F(i)-2h run through -h,...,h. This represents the centered additive map theta(x)=F(x+h)-h, for which both theta(x) and x+theta(x) permute [-h,h]. The correspondence

    p(a)=s-1-F(psi(a)),
    F(i)=s-1-p(psi^(-1)(i))

is a bijection. Indeed p(a)-psi(a)=-(i+F(i)-2h), i=psi(a). Write J(i)=s-1-i. Then p=J F psi, so

    p_b^(-1) p_a = psi^(-1) F_b^(-1) F_a psi.

Thus products of admissible pairs can be transferred from a fixed block of an additive permutation.

## 2. Seven finite residual completions and a uniform embedding

The block arrangement is adapted from Theorem 2.1 of Donovan and Grannell, [On the number of additive permutations and Skolem-type sequences](https://oro.open.ac.uk/49513/1/additiveperms.pdf). The following specialized arrangement and seven rows can be checked directly; no counting theorem is assumed.

Write s=14k+7+2e, k>=1, 0<=e<=6. For any seven-point additive vector g construct F by the following disjoint blocks; a row (u,v,p) means F(u+i)=v+p(i). Use g0=[6,4,2,0,5,3,1] outside the first block.

| Blocks | Row start u | Column start v | Local permutation p |
| --- | --- | --- | --- |
| D_i, 0<=i<k | 7i | 7k+e+7i | g if i=0, otherwise g0 |
| E_i, 0<=i<k | 7k+7+e+7i | 7i | g0 |
| R | 7k | 14k+e | R_e |
| S | s-e | 7k | S_e |

R_e has length 7+e and S_e length e. Their required identity is

    {i+R_e(i)-6-e} union {i+S_e(i)+1-e} = [-e-3,e+3],

each once. The complete residual rows are:

| e | R_e | S_e |
| --- | --- | --- |
| 0 | 3,4,5,6,0,1,2 | empty |
| 1 | 3,4,2,6,7,5,0,1 | 0 |
| 2 | 3,4,2,7,8,1,5,6,0 | 0,1 |
| 3 | 3,4,2,5,9,7,0,8,6,1 | 0,1,2 |
| 4 | 3,4,2,5,8,1,9,10,6,7,0 | 0,1,2,3 |
| 5 | 3,4,2,5,6,9,0,11,8,10,7,1 | 0,1,2,3,4 |
| 6 | 3,4,2,5,6,1,8,9,11,12,10,7,0 | 0,1,2,3,4,5 |

Rows and columns partition [0,s-1]. The centered sums from D_i and E_i are respectively [-h+14i,-h+14i+6] and [-h+14i+7,-h+14i+13]. R and S supply the remaining interval [7k-e-3,7k+e+3]. Therefore F is additive. Only its first seven rows depend on g.

## 3. A uniform transposition from four admissible maps

The following admissible seven-point maps, listed as images of 0,...,6, satisfy b0^(-1) a3 b2^(-1) a1=(0,2):

    b0 = [3,1,0,6,2,4,5]
    a3 = [3,5,0,2,4,6,1]
    b2 = [2,1,0,5,3,4,6]
    a1 = [0,6,2,4,5,3,1].

For each map p convert it to its additive vector F_p by Section 1, embed that vector by Section 2, and convert back to an s-point admissible map P_p. The four embedded maps agree outside the first additive block.

On the seven row indices of that block, the product of additive pairs is conjugate by psi_7 to (0,2); because psi_7(0)=0 and psi_7(2)=1, this row product is the transposition (0,1). On s-point copy indices the conjugation is by psi_s^(-1). Since psi_s^(-1)(i)=2i mod s, the product P_b0^(-1) P_a3 P_b2^(-1) P_a1 is exactly the transposition tau=(0,2), fixing every other copy index. This proves the four-map identity for every odd s>=21, independently of the tested range.

Both I and sigma(a)=a+1 mod s are admissible (see the modular-half lemma). Hence tau_j=sigma^j tau sigma^(-j) swaps j and j+2 modulo s, and is a word in admissible pair factors b^(-1)a: tau needs two such pairs; sigma and sigma^(-1) each need one, using I as the other factor.

## 4. Arbitrary cycle partitions with at most 3s-2 pair factors

Order the copy indices as v_i=2i mod s, i=0,...,s-1. Cut this list into consecutive blocks of sizes lambda_1,...,lambda_c. In each block select its consecutive path edges (v_i,v_(i+1)). In total there are t=s-c selected edges, and their graph is a forest with those c path components.

The product of these t transpositions, in **any order**, has one permutation cycle on each component of that forest. To prove this, start with the identity, whose cycles are singletons. Each successive forest edge joins two components of the previously selected edges. By induction these components are two distinct permutation cycles. Multiplying by a transposition between them merges those two cycles into one. Thus the final cycle lengths are precisely lambda. This observation lets us sort the selected edges by j=2i mod s instead of retaining their original order.

Let the sorted exponents be 0<=j_1<...<j_t<s. Their transposition product is

    sigma^(j_1) tau sigma^(j_2-j_1) tau ... tau sigma^(-j_t).

For a nonempty list, replace the final power by sigma^(s-j_t); the total positive shift exponent is then s. The t copies of tau cost 2t pair factors, while the shift powers cost at most s pairs. Reducing any power modulo s to a shortest signed representative can only shorten this word. Consequently L<=s+2t<=3s-2. For t=0 the product is identity and L=0. This is the exact construction implemented by partition_word; it requires no permutation search.

The earlier implementation partition_word_uncompressed is retained for historical reproducibility. Its quadratic bound is superseded by this forest-order argument.

## 5. Put the word on a base cycle and apply the labeling formula

Write the word from Section 4 as Q_1...Q_L, with each Q_j=b_j^(-1)a_j and all a_j,b_j admissible. If the base cycle has half-length r>=L, use reversed word order as its first L transition factors and identity factors thereafter. Specifically if transition i is b^(-1)a, put pi1_i=a and pi0_(i+1 mod r)=b. Every pi0 and pi1 slot is used once, so there is no conflicting assignment. The full monodromy is Q_1...Q_L.

Its cycles have sizes lambda, and hence the lifted core half-lengths are r*lambda. The graceful labels are explicit:

    A' = s f(A),             D' = s f(D)+h,
    B'_(i,a) = s f(b_i)+psi(a),
    C'_(j,a) = s f(c_j)+a-h.

The positivity, edge-difference blocks, injectivity, label bounds and core simplicity have all been proved in PROOFS_odd_cycle_lifts.md. Applying that lemma completes the theorem.

In particular, for any r=2 mod4 and any positive m,k, the R seed on C_(2r) is eligible. Therefore, for every odd s>=21 and every partition lambda of s with r>=L(s,lambda), Ala(m, union_i C_(2r*lambda_i), k) is graceful for **all** m,k>=1. Choosing r>=3s-2 suffices uniformly over all partitions. Any target graph isomorphic to this union receives the labels by traversing its cycles and transporting the displayed construction.

This does not cover arbitrary half-length lists: the common factor r, eligibility of the base seed, and the word-length bound are substantive restrictions. Failure of these sufficient hypotheses proves nothing about nongracefulness.

## Reproducibility

- additive_lift_generators.py implements the finite constants, block formula, pair word and lifted labels. Its make_certificate function was used to discover the constants; normal construction loads them and performs no search.
- verify_uniform_odd_splitting.py checks all seven residual identities, the four local maps, random monodromy products, and complete graphs with the independent general_t2 verifier.
- results/uniform_odd_splitting_linear_verification.json records the linear construction checks. The older uniform_odd_splitting_verification.json and compressed full witnesses remain for the earlier version.
- All full labeling witnesses are saved as results/uniform_split_*.json.gz, with uncompressed SHA-256 values in the verification reports.

The proof is parameter-uniform; finite checks supplement, rather than establish, the universal quantifiers.


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
