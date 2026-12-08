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


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
