این لم‌ها برچسب‌گذاری یک گراف را به گراف بزرگ‌تر منتقل می‌کنند. پیش از استفاده باید تمام شرط‌های تزریق، نظم لایه‌ها و ساختار هسته کنترل شود. فرمولی که آن شرط‌ها را ندارد، خودکار قابل بالابری نیست.

## متن کامل اثبات: PROOFS_outer_extension

# Two-sided outer-layer extension, conditional on an arithmetic seed

Date: 2026-11-12. This lemma applies to any fixed 2-regular core; it does not assert that all cores admit the required seeds.

Let f be a graceful labeling of Ala(m0,G,k0), with n vertices per core side, and q0=n(m0+k0+2). Suppose:

    f(B)={0,g,...,g(n-1)},
    f(C)={X,X+h,...,X+h(n-1)},
    max f(B union D)<min f(A union C),
    min f(A)>max f(C).

Here g,h are positive integers, independent of vertex ordering. For any a,b>=0 one can label Ala(m0+ga,G,k0+hb) explicitly as follows:

    B labels: unchanged from the seed,
    C labels: old C labels + bhn,
    old A labels: old A labels + bhn,
    new A labels: q0+bhn+tgn-e,
                  1<=t<=a, 0<=e<g,
    old D labels: unchanged,
    new D labels: X+thn-1-e,
                  1<=t<=b, 0<=e<h.

### Proof by two commuting operations

Adding g new A vertices with labels q+gn-e, e=0,...,g-1, gives differences q+1,...,q+gn because g beta+e enumerates 0,...,gn-1. New labels are above the old maximum, so injectivity and the alpha/outer ordering persist.

To add h new D vertices, shift the entire high class A union C upward by hn. Every old edge difference increases by hn, giving hn+1,...,hn+q. The h new labels are X+hn-1-e. Their differences to the shifted C labels are h gamma+1+e, which give exactly 1,...,hn.

The new D labels lie above all old B,D labels and below the new C minimum. They also lie below new A because the old A minimum exceeded the old C maximum. Thus there are no vertex collisions. All labels remain within the new edge count. Both hypotheses on arithmetic sets persist, with X shifted by hn; the operations commute. Repeating them gives exactly the displayed formulas.

### Why this is only conditional progress

For a seed with C as an arithmetic progression, this reduces all reachable outer parameters to a residue class (m mod g,k mod h). To prove the full goal by this route, one must still prove existence and explicit formulas for enough seeds for **every** core, n and outer residue. No such seed theorem is asserted here.

The previously proved S constructions provide valid examples with g=1,h=2. For n divisible by four, starting at m0=1,k0=2 recovers all m and even k. The tests in results/outer_extension_validation.json check the implementation using those real seeds.


## متن کامل اثبات: PROOFS_relaxed_outer_extension

# A weaker sufficient condition for two-sided outer extension

Let a graceful seed have B={0,g,...,g(n-1)} and C={X,X+h,...,X+h(n-1)}.
It suffices that min(A)>max(B), X>max(B union D), and that no seed A label
belongs to

    {X-1-e-t*h*n : 0<=e<h, t>=0}.

The old condition min(A)>max(C) is unnecessary. Only the displayed actual
edge orientations are needed; there is no edge between A and D.

For a,b>=0 retain B and the old D labels, shift old A,C by bhn, and add

    new A: q0+bhn+vgn-e, 1<=v<=a, 0<=e<g;
    new D: X+whn-1-e,   1<=w<=b, 0<=e<h.

Every old edge crosses from A or C to B or D with the indicated sign, so
its difference increases by bhn. Each D block fills the next hn values
below the shifted old differences. Indeed, to a shifted C label X+h*i+bhn
its differences are (b-w)hn+h*i+1+e. Together they partition [1,bhn].
New A blocks then fill [q0+bhn+1,q0+bhn+agn].

The new D labels lie above old B,D and below shifted C. Distinct D blocks
are disjoint. Their only remaining possible collision is with shifted old
A: equality is precisely A=X-1-e-(b-w)hn, excluded by the hypothesis.
New A labels exceed all shifted old labels and all new D labels. Bounds
follow from X<=q0 and the seed bounds. This proves graceful labeling of
Ala(m0+ga,G,k0+hb) for all a,b>=0.

Implementation: relaxed_outer_extension.py. The forbidden-set test is
finite: for A<X it is exactly (X-A-1) modulo hn < h. This is a sufficient
construction theorem. Current searches have not yet found a new odd-n
family satisfying its premises. Their failures are not negative graph
classifications.


## متن کامل اثبات: PROOFS_odd_cycle_lifts

# Odd edge-dependent lifts of eligible Ala seeds

These are sufficient constructions, not an arbitrary-core classification. Let f be a graceful labeling of Ala(m,G,k), with q=n(m+k+2), satisfying

    max f(B union D)<min f(A union C),
    max f(A)=q,
    min f(C)-max f(B)>=2.

Let s=2h+1 be positive and odd, and let psi(a)=a/2 for even a and (a+s)/2 for odd a, 0<=a<s. Both psi and the identity permute [0,s-1]. Call a permutation pi admissible if {pi(a)-psi(a):0<=a<s}=[-h,h], with multiplicity one. Identity and cyclic shift a->a+1 mod s are admissible: a-psi(a) has the stated range; adding one changes only its largest entry h into -h when the shift wraps.

Replace every core vertex by s vertices. Choose an admissible permutation pi_e independently for each original core edge bc, and join (b,a) to (c,pi_e(a)). Keep all complete AB and CD joins and the original m and k outer vertices. Give the new vertices labels

    F(A)=s f(A),
    F(D)=s f(D)+h,
    F(b,a)=s f(b)+psi(a),
    F(c,a)=s f(c)+a-h.

## Proof of gracefulness

The new edge count is sq. An AB edge whose old difference is d has the s differences sd-psi(a), exactly [s(d-1)+1,sd]. A CD edge has differences sd+a-2h, the same interval. A lifted core edge has differences sd+pi_e(a)-psi(a)-h, again the same interval. Each is positive, so the old orientation remains valid. Old edge differences 1,...,q therefore partition the new differences into the disjoint blocks 1,...,sq.

We must also prove vertex injectivity; edge coverage alone is insufficient. Within any one layer, the copy residues and distinct old labels give disjoint blocks. Between A and C, equality would imply s(f(A)-f(C))=a-h, whose right side has magnitude less than s; it would force equal old labels. The same argument applies between B and D, with residual psi(a)-h. A and B and C and D are separated by the old alpha inequality after scaling: their minimum new gap is s-(s-1)=1. A and D have gap at least s-h>0. Finally C and B have minimum gap at least 2s-h-(s-1)=s-h+1>=2 by the gap hypothesis. Thus all vertices are distinct. All labels lie in [0,sq]: C has old label at most q-1 because q occurs in A, and other bounds follow immediately. F(A) attains sq. The new core is simple and 2-regular because every pi_e is bijective and the two old neighbors of every core vertex are distinct. The three seed premises persist, so this operation can be iterated.

## Cycle lengths from monodromy

On a base component of half-length r>=2 write edges B_i-C_i (map pi0_i) and B_i-C_(i+1 mod r) (map pi1_i). Traversing from B_i to B_(i+1) changes the copy index by pi0_(i+1)^(-1) composed with pi1_i. Consequently one turn around the base component induces

    rho=pi0_0^(-1) pi1_(r-1) pi0_(r-1)^(-1) ... pi0_1^(-1) pi1_0,

where products act right to left. If the cycle lengths of rho are lambda_1,...,lambda_j, the lifted component has cycle half-lengths r*lambda_1,...,r*lambda_j. This follows by returning to the same base vertex after each r steps: a copy index returns after exactly its orbit length under rho.

For shifts pi0_i(a)=a+v0_i and pi1_i(a)=a+v1_i, with each voltage 0 or 1, rho is shift by V=sum_i(v1_i-v0_i) modulo s. Hence the result has gcd(s,V) components, each of half-length rs/gcd(s,V). In particular one nonzero voltage joins all s copies into one longer component.

Implementation: odd_cycle_lifts.py (shift version), permutation_lifts.py (general admissible permutations). Their graph checks canonicalize the resulting cycles and verify every vertex and edge independently with general_t2.verify.

## Complete fixed-factor splitting catalogs for s=7 and s=9

For any partition lambda of 7 or 9, the accompanying finite tables give four admissible permutations b0,a1,b2,a3 whose product b0^(-1) a3 b2^(-1) a1 is a permutation of cycle type lambda. Put these maps respectively on pi0_0, pi1_0, pi0_1, pi1_(r-1); put identity on all other edges. These four slots are distinct even when r=2. The displayed monodromy formula then reduces to exactly that four-factor product. Thus **every** eligible seed component of half-length r can be replaced by the half-lengths r*lambda, for every partition of 7 (respectively 9). Different components choose their partitions independently.

The complete witnesses are LIFT_CATALOGUE_7.md and LIFT_CATALOGUE_9.md, with machine-readable versions results/seven_fold_catalogue.json and results/nine_fold_catalogue.json. The independent, search-free verifier verify_lift_catalogues.py checks that every required partition is present, each row contains four permutations with balanced differences, and their product equals the stated canonical representative. There are exactly 15 partitions of 7 and 30 of 9. These finite algebraic identities together with the theorem above prove the assertion for every base r and every eligible m,k, rather than merely for the graphs used in testing. No assertion for every odd splitting factor is inferred from the two catalogs.

## Restricted even-factor obstruction

If two permutations pi,sigma of 0,...,s-1 and an integer offset produce an interval of s consecutive residuals pi(a)-sigma(a)+c, their sum is sc, divisible by s. For even s, an interval of s consecutive integers has sum congruent to s/2 modulo s, a contradiction. Thus the same edgewise consecutive-block scheme cannot have even s. This does not prove nongracefulness of any Ala graph.


## متن کامل اثبات: PROOFS_uniform_odd_splitting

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


## متن کامل اثبات: PROOFS_edge_path_padding

# Conditional normalized-R extension of one cycle by four vertices per side

Date: 2026-11-14. The operation here is a rigorously checkable construction when its finite local conditions hold. Existence of suitable insertion cuts and a path for every input core has **not** been proved.

Use the normalized R formulation of PROOFS_R_trades.md: n=2r, r odd, B labels b=0,...,2r-1, r C labels u=0,...,r-1 in each color, and edge quantities K+u-b=[1,2r] separately in each color, K=(3r+1)/2.

Choose 0<=b1<=b2<=2r and, independently for each C color, 0<=c1<=c2<=r. Map old labels to

    b'=b+2*[b>=b1]+2*[b>=b2],
    u'=u+[u>=c1]+[u>=c2].

Add four new B vertices with labels b1,b1+1,b2+2,b2+3. In each C color add two new vertices with labels c1,c2+1. The B set is now exactly [0,2r+3]; each color's C set is [0,r+1]. The new normalized constant is K'=K+3.

Remove one old edge (b,c). Require that all retained edge quantities K'+u'-b' are distinct within their colors and belong to [1,2r+4]. Let M_0,M_1 be the missing quantities in each color. Next select a path

    old-b, new-C, new-B, new-C, new-B, new-C, new-B, new-C, new-B, old-c

using each new B and each new C exactly once. Require its nine colored quantities to be exactly M_0 and M_1, each once. Under these conditions every normalized difference [1,2r+4] is present once in each color.

The original core was simple and 2-regular. Replacing one edge by this internally new nine-edge path preserves simplicity and degree two. Its affected component grows by four B and four C vertices, so its half-length increases by four; all other components retain their half-lengths. The normalized-R transfer theorem then gives explicit graceful Ala labels for every m,k>=1. No extra search in those outer parameters is needed.

edge_path_padding.py searches these finite conditions. Its original single-cut version inserted a contiguous four-label B block and contiguous two-label blocks in each C color, and all inspected cases failed that narrower template. Splitting the inserted labels into two blocks exposed valid extensions for most inspected certificate/component pairs; these are saved in results/edge_path_padding_split.json. verify_edge_path_padding.py checks their normalized identities, the claimed cycle change, and complete Ala graphs independently. Counts are in results/edge_path_padding_verified.json.

Success proves only the displayed extension instance and its all-m,k transfer. Failure of either insertion template proves no graph nongracefulness. A universal existence theorem for the local cuts/path, or a stable class of certificates closed under this operation, remains an open step in this research.


## متن کامل اثبات: PROOFS_gear_route

# The normalized gear route

Date: 2026-11-12. This is a conditional construction and an exact reformulation, not a general solution for arbitrary cycle partitions.

## 1. A gear seed extends the side with one outer vertex

Let G be any 2-regular bipartite core with n vertices per side, and let H be G with a new A vertex adjacent to every B vertex (D is absent). H has 3n edges. Suppose it has a graceful seed with

    f(A)=n, f(C)={0,...,n-1}, f(B)>n.

Then Ala(1,G,k) is graceful for every k>=1: retain these labels and assign

    f(D_l)=(4+l)n,     0<=l<k.

Each D_l contributes [(3+l)n+1,(4+l)n], disjoint from the old gear differences [1,3n]. The new labels lie above all old labels, so injectivity is immediate, and the largest label is (k+3)n=q. Reversing the layers gives Ala(k,G^T,1) as well. For a union of cycles, transpose is isomorphic by reversing each component's indexing.

For a single cycle G=C_(2n), H is the ordinary gear graph; for several cycles it is a common-hub union of gears. General alpha-labeling results for a gear do **not** by themselves establish this more constrained seed with exactly these low-label sets, or establish it for common-hub unions.

## 2. Exact triple-cover reformulation

Write each B label as n+d. For a neighboring C label c, put u=n-c, so u ranges over 1,...,n. If a B vertex meets the two C values corresponding to u,v, its three incident edge differences are

    {d, d+u, d+v}.

Thus the normalized gear seed is equivalent to:

- partition [1,3n] into n triples {d,d+u,d+v}, with 1<=d<=2n and 1<=u<v<=n;
- each u in [1,n] is used exactly twice as a gap;
- the multigraph on gap-vertices u whose edges are the pairs {u,v} has the requested cycle half-length partition.

Two parallel edges represent a half-length-two component and are allowed; loops are forbidden. Traversing this multigraph recovers the canonical core b_i~c_i,c_(i+1). Labels are B=n+d, C=n-u and A=n. Conversely any normalized gear seed gives exactly these triples, so the reformulation is an equivalence for the template.

## 3. A necessary modular condition, independent of the core

Summing the triple cover gives

    3 sum d + 2 sum_(u=1)^n u = sum_(w=1)^(3n) w,

because every gap u is used twice. Therefore

    sum d = n(7n+1)/6.

This must be an integer, excluding n=1 mod3. The factor two imposes no further restriction. This proves why the normalized consecutive-low-label template fails in that residue class, not why the Ala graph fails to be graceful.

More generally, if the entire low class of a gear is [0,n] but the hub has label a (so C=[0,n] minus {a}), summing the degrees gives

    3 sum_(B) f = (11n^2+5n)/2 + (n-2)a.

Consequently a=0 mod3 is necessary when n=0 mod3, a=2 mod3 is necessary when n=1 mod3, and this equation imposes no a restriction when n=2 mod3. These are still only template conditions.

## 4. Implementation and observations

gear_cover.cpp searches the triple cover with degree and component-size constraints; scan_gear_cover.py reconstructs the graph and verifies resulting Ala labels independently for k=1,2,7,21. The search is bounded; UNKNOWN does not imply anything negative. EXHAUSTED_TEMPLATE refers only to the normalized gear cover, not the full graceful problem.

For n=3..9, successful covers were found for 19 core partitions. The normalized template was exhausted without success for (2,3) at n=5, (3,3) at n=6, and (2,2,2,2) at n=8; these software results are not presented as independent mathematical impossibility proofs. The n=4 and7 cases are excluded by the proved divisibility condition. The detailed statuses and seed labels are in results/gear_triple_cover.json.

A separate earlier search fixed C_i=i in cyclic order, which is a stronger condition; its failures should not be confused with failure of the unrestricted C-permutation triple cover. For example, the single n=5 cycle succeeds when C is permuted, even though fixed C order failed.

## 5. Where this leaves the full goal

A closed construction of these triple covers for varying n and arbitrary prescribed components would be useful for one-outer-layer cases, but even that would not address all m,k. Furthermore this template already has genuine restricted cases and a modular obstruction, so it cannot alone prove the full objective. Future formula search must allow other low-label sets or hub positions when required.

## 6. Why the compact-low gear route cannot directly cover large m

Suppose in H=A--B--C (D absent), with |A|=m, |B|=|C|=n>=3, one demands an alpha labeling with C=[0,n-1], A=[n,n+m-1] and all B labels above them. Then such a labeling is impossible whenever m>=n.

Indeed q=n(m+2) must label a B vertex, since label zero is in C. For every B value x, its m A-B differences form [x-(n+m-1),x-n]. To avoid repeated differences, ordered B values must be spaced by at least m. The second-largest B value is therefore at most q-m<=q-n. Every core difference from those smaller B vertices is at most q-n, and every A-B difference is also at most q-n. Thus all n labels q-n+1,...,q would have to be produced by the two core edges at the largest B vertex. Since n>=3 this is impossible.

This rules out extending the normalized single-hub route to the entire objective merely by packing all low A,C labels into one consecutive interval. It is not a non-gracefulness result for H with unrestricted label sets, or for Ala.


## متن کامل اثبات: LIFT_CATALOGUE_7

# 7-fold cycle-splitting catalogue

Permutation lists use indices 0 through 6. Each row is independently checked by verify_lift_catalogues.py.

| Partition | pi0(B0) | pi1(B0) | pi0(B1) | pi1(last B) |
|---|---|---|---|---|
| 1+1+1+1+1+1+1 | 3 6 2 5 1 4 0 | 3 6 2 5 1 4 0 | 3 6 2 5 1 4 0 | 3 6 2 5 1 4 0 |
| 1+1+1+1+1+2 | 3 5 0 2 4 6 1 | 2 1 0 5 3 4 6 | 2 4 0 6 5 3 1 | 3 1 0 6 2 4 5 |
| 1+1+1+1+3 | 3 5 0 2 4 6 1 | 0 5 3 2 1 4 6 | 3 5 0 2 4 6 1 | 0 5 3 2 1 4 6 |
| 1+1+1+2+2 | 3 6 2 5 1 4 0 | 2 1 0 5 3 4 6 | 2 1 0 3 5 6 4 | 3 6 2 5 1 4 0 |
| 1+1+1+4 | 3 5 0 2 4 6 1 | 1 6 0 2 5 4 3 | 1 4 3 2 0 5 6 | 3 1 2 4 0 6 5 |
| 1+1+2+3 | 1 6 4 3 2 5 0 | 2 4 0 6 5 3 1 | 2 1 0 6 5 4 3 | 1 2 3 4 5 6 0 |
| 1+1+5 | 1 6 0 2 5 4 3 | 2 5 4 3 1 6 0 | 0 2 4 6 1 3 5 | 0 1 2 3 4 5 6 |
| 1+2+2+2 | 2 3 1 6 5 4 0 | 1 2 0 5 4 3 6 | 2 1 0 6 5 4 3 | 1 2 3 4 5 6 0 |
| 1+2+4 | 1 6 0 2 5 4 3 | 2 1 0 6 5 4 3 | 1 2 3 4 5 6 0 | 0 1 2 3 4 5 6 |
| 1+3+3 | 0 6 2 4 5 3 1 | 1 3 4 2 0 6 5 | 1 6 0 2 5 4 3 | 0 1 3 6 5 4 2 |
| 1+6 | 0 1 3 6 5 4 2 | 0 6 2 4 5 3 1 | 0 1 3 6 5 4 2 | 0 1 2 3 4 5 6 |
| 2+2+3 | 3 1 2 4 0 6 5 | 1 6 0 2 5 4 3 | 2 1 0 5 3 4 6 | 2 1 4 6 0 5 3 |
| 2+5 | 3 5 0 2 4 6 1 | 2 1 0 3 5 6 4 | 1 6 4 5 0 3 2 | 3 1 0 6 2 4 5 |
| 3+4 | 3 1 0 6 2 4 5 | 3 1 2 4 0 6 5 | 1 3 4 2 0 6 5 | 0 1 2 3 4 5 6 |
| 7 | 3 6 2 5 1 4 0 | 1 2 3 4 5 6 0 | 0 1 2 3 4 5 6 | 3 6 2 5 1 4 0 |

---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.


## متن کامل اثبات: LIFT_CATALOGUE_9

# 9-fold cycle-splitting catalogue

Permutation lists use indices 0 through 8. Each row is independently checked by verify_lift_catalogues.py.

| Partition | pi0(B0) | pi1(B0) | pi0(B1) | pi1(last B) |
|---|---|---|---|---|
| 1+1+1+1+1+1+1+1+1 | 4 8 3 7 2 6 1 5 0 | 4 8 3 7 2 6 1 5 0 | 4 8 3 7 2 6 1 5 0 | 4 8 3 7 2 6 1 5 0 |
| 1+1+1+1+1+1+1+2 | 0 1 5 8 3 4 2 6 7 | 3 6 5 8 2 4 1 7 0 | 3 6 1 2 4 5 0 7 8 | 0 1 2 3 4 5 6 7 8 |
| 1+1+1+1+1+1+3 | 4 8 3 7 2 6 1 5 0 | 4 8 0 7 2 3 5 6 1 | 4 8 0 7 2 3 1 5 6 | 4 8 3 7 2 6 1 5 0 |
| 1+1+1+1+1+2+2 | 4 8 3 7 2 6 1 5 0 | 1 2 5 8 0 6 3 4 7 | 1 2 5 8 0 3 6 7 4 | 4 8 3 7 2 6 1 5 0 |
| 1+1+1+1+1+4 | 4 8 3 7 2 6 1 5 0 | 1 3 4 8 2 6 7 5 0 | 1 3 5 8 2 4 6 7 0 | 4 8 0 7 2 3 1 5 6 |
| 1+1+1+1+2+3 | 4 8 3 7 2 6 1 5 0 | 2 8 1 4 3 6 7 5 0 | 2 8 1 4 6 3 0 7 5 | 4 8 3 7 2 6 1 5 0 |
| 1+1+1+1+5 | 0 1 2 3 4 5 6 7 8 | 2 1 5 3 0 8 6 7 4 | 2 1 5 7 0 4 6 8 3 | 0 1 2 8 5 4 7 6 3 |
| 1+1+1+2+2+2 | 4 1 0 8 3 7 6 5 2 | 3 7 0 2 6 8 1 5 4 | 3 7 5 6 0 8 2 4 1 | 4 1 2 8 0 6 3 5 7 |
| 1+1+1+2+4 | 0 1 2 3 4 5 6 7 8 | 4 8 2 3 1 7 5 6 0 | 4 8 2 6 0 3 5 7 1 | 0 1 2 8 5 4 7 6 3 |
| 1+1+1+3+3 | 4 8 3 7 2 6 1 5 0 | 4 8 0 2 3 7 5 6 1 | 4 8 0 7 2 3 1 5 6 | 4 8 3 7 2 6 1 5 0 |
| 1+1+1+6 | 0 1 2 3 4 5 6 7 8 | 4 2 3 6 5 8 1 7 0 | 4 2 3 7 5 6 1 8 0 | 0 1 2 8 5 4 7 6 3 |
| 1+1+2+2+3 | 4 8 3 7 2 6 1 5 0 | 0 8 2 5 4 3 7 6 1 | 0 8 5 2 3 4 1 7 6 | 4 8 3 7 2 6 1 5 0 |
| 1+1+2+5 | 0 1 2 3 4 5 6 7 8 | 4 7 1 2 0 8 6 5 3 | 4 7 2 5 0 3 6 8 1 | 0 1 2 8 5 4 7 6 3 |
| 1+1+3+4 | 0 2 4 8 1 3 7 6 5 | 4 1 3 7 5 6 0 8 2 | 4 7 1 2 5 8 0 6 3 | 0 1 2 3 4 5 6 7 8 |
| 1+1+7 | 0 1 2 3 4 5 6 7 8 | 4 1 3 7 5 6 0 8 2 | 4 1 2 8 5 7 0 6 3 | 0 1 2 8 5 4 7 6 3 |
| 1+2+2+2+2 | 1 2 4 8 6 5 3 7 0 | 4 6 1 8 5 3 0 7 2 | 4 1 3 6 0 8 2 5 7 | 1 2 3 4 5 6 7 8 0 |
| 1+2+2+4 | 0 1 2 3 4 5 6 7 8 | 3 1 2 8 0 6 7 5 4 | 3 2 1 5 4 8 7 6 0 | 0 1 2 8 5 4 7 6 3 |
| 1+2+3+3 | 0 1 2 3 4 5 6 7 8 | 3 1 2 8 0 6 7 5 4 | 3 2 1 5 0 8 7 4 6 | 0 1 2 8 5 4 7 6 3 |
| 1+2+6 | 0 1 2 3 4 5 6 7 8 | 4 2 3 7 1 5 6 8 0 | 4 3 2 8 1 7 6 5 0 | 0 1 2 8 5 4 7 6 3 |
| 1+3+5 | 0 1 5 3 4 8 2 6 7 | 0 4 2 8 5 3 7 6 1 | 0 8 3 2 1 4 7 6 5 | 0 1 2 3 4 5 6 7 8 |
| 1+4+4 | 0 1 2 3 4 5 6 7 8 | 4 2 3 7 1 5 6 8 0 | 4 1 2 8 0 7 6 5 3 | 0 1 2 8 5 4 7 6 3 |
| 1+8 | 3 7 2 6 1 5 0 4 8 | 3 7 0 2 6 5 4 8 1 | 3 1 5 7 0 4 2 8 6 | 3 7 0 2 6 4 1 8 5 |
| 2+2+2+3 | 0 1 5 8 3 4 6 7 2 | 3 1 0 4 2 8 7 5 6 | 1 3 5 8 2 4 6 7 0 | 0 1 2 3 4 5 6 7 8 |
| 2+2+5 | 3 7 2 6 1 5 0 4 8 | 2 4 5 7 0 3 6 8 1 | 4 2 3 7 5 6 1 8 0 | 3 7 0 2 6 4 1 8 5 |
| 2+3+4 | 4 8 3 7 2 6 1 5 0 | 1 2 4 6 0 3 5 7 8 | 2 1 0 4 6 8 3 5 7 | 4 8 3 7 2 6 1 5 0 |
| 2+7 | 3 6 0 8 2 5 7 4 1 | 3 1 0 8 6 7 4 5 2 | 1 3 5 8 2 4 6 7 0 | 3 6 1 2 0 4 5 7 8 |
| 3+3+3 | 4 8 3 7 2 6 1 5 0 | 1 2 3 4 5 6 7 8 0 | 3 1 2 6 4 5 0 7 8 | 4 8 3 7 2 6 1 5 0 |
| 3+6 | 4 1 0 8 3 7 6 5 2 | 3 2 1 7 0 6 5 4 8 | 1 3 4 8 2 6 7 5 0 | 4 1 2 8 0 6 3 5 7 |
| 4+5 | 3 1 2 5 0 4 7 8 6 | 3 2 1 4 6 8 5 7 0 | 4 8 1 2 3 5 0 7 6 | 3 7 5 2 1 8 0 6 4 |
| 9 | 4 8 3 7 2 6 1 5 0 | 1 2 3 4 5 6 7 8 0 | 0 1 2 3 4 5 6 7 8 | 4 8 3 7 2 6 1 5 0 |

---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.


## راهنمای منابع

متن‌های این بخش از فایل‌های پژوهشی موجود گردآوری شده‌اند. منبع قابل ویرایش هر اثبات در پوشهٔ sources همراه همین گزارش است. ترتیب زمانیِ جمله‌های وضعیت با جدول گزارش نهایی تطبیق داده شود. متن‌های انگلیسی در پیوست، با زبان اصلی حفظ شده‌اند.
