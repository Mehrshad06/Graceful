# A finite certificate for parameter-uniform periodic labelings

Date: 2026-11-14. This is a sufficient construction theorem with an explicit verification procedure. It is not a necessary-and-sufficient classification of Ala graphs. No sampled parameter range is substituted for the identities below.

## Setup

Fix a simple 2-regular bipartite core G with n vertices in each side, an outer seed size m0>=1, and a permutation beta of 0,...,n-1. Let g>=1 and label B_i=g*beta_i. Fix E exceptional D vertices and J>=1 arithmetic streams, with period p=Jn. Use the nonnegative integer parameter t and set

    k=E+Jt,             q=pt+Q,             Q=n(m0+E+2).

Each exceptional D, each A and each C receives an affine label a*t+c, with a in {0,p}. A stream j consists of D labels delta_j+p*l for 0<=l<t. The stream offsets are nonnegative and pairwise distinct modulo p.

For a constant C label c require delta_j-c>0 for every stream. For a high C label pt+c require p+c-delta_j>0. These conditions put C below or above the whole corresponding stream, respectively. They concern the streams, not the exceptional D labels, which can be low or high.

## 1. Express the growing edge sets as residue strips

For a constant C vertex, its differences to stream j are

    delta_j-c+p*l,                   0<=l<t.

For a high C vertex, reverse the stream index to obtain

    p+c-delta_j+p*l,                 0<=l<t.

There are nJ=p such strips. Denote their positive starts by a_i. Require their residues modulo p to cover 1,...,p exactly once. For residue r, write its unique start as a_r=r+p*u_r, u_r>=0. Thus its growing CD strip occupies indices u_r,...,u_r+t-1 in that residue class.

The complete target interval [1,q] has, in residue r, indices

    0,...,t+h_r-1,       h_r=floor((Q-r)/p)+1.

Here h_r>=0 because Q>0 and 1<=r<=p. Require 0<=u_r<=h_r. The complement of the strip in this residue class consists exactly of

    fixed values:       r+p*j,          0<=j<u_r;
    affine values:      pt+r+p*j,       u_r<=j<h_r.

This identity holds for every t>=0. At t=0 the two displayed lists partition the target residue class with no strip entries. Across all residues the number of complementary values is sum(h_r)=Q.

## 2. Check all remaining edge expressions as two finite multisets

The edges outside the growing streams are AB, the 2n core edges, and the nE edges to exceptional D vertices. Their number is mn+2n+nE=Q (here m=m0).

If the two endpoint labels have the same slope, their absolute difference is a fixed constant. Otherwise the difference is eventually pt+c: choose t large enough that the endpoint with slope p is larger. Collect the fixed constants in F and the affine constants c in H. The finite certificate requires

    F = multiset{r+p*j : 1<=r<=p, 0<=j<u_r},
    H = multiset{r+p*j : 1<=r<=p, u_r<=j<h_r}.

The right sides are explicit, finite lists. Together with Section 1 these identities prove that the edge differences are exactly [1,q], with multiplicity one, for every parameter at which the indicated signs are valid. In particular, a candidate is not accepted merely because it works at the discovery parameter.

Exceptional D labels may have either slope. For example, two high endpoints pt+c,pt+d contribute the fixed difference |c-d|, while a high and a constant endpoint contribute an eventually positive affine difference. periodic_multi.py implements all these cases.

## 3. Prove vertex injectivity and label bounds for the infinite parameter range

The finite list of A,B,C and exceptional D labels has slopes 0 or p. Equal slopes require unequal constants. Two different slopes can coincide at at most one integer t; choose t_min larger than every nonnegative integer collision root. A fixed negative vertex label is rejected. A high label pt+c with c>Q is rejected. Every other finite vertex bound 0<=a*t+c<=pt+Q holds from an explicitly computed threshold onward.

For stream labels, the bounds are automatic for every nonempty stream when delta_j>=0 and delta_j-p<=Q. Their internal labels are distinct, and the streams are disjoint because their offsets differ modulo p.

A fixed finite vertex label c collides with a stream eventually exactly when c>=delta_j and c-delta_j is divisible by p: the coincident stream index is fixed and eventually included. A high finite label pt+c collides with a stream eventually exactly when c-delta_j is divisible by p and (c-delta_j)/p<=-1: the coincident index is t+(c-delta_j)/p. Reject these possibilities. Otherwise no finite/stream collision occurs at any admissible t.

Finally choose t_min to ensure k>=1 and every unequal-slope edge has the sign used in Section 2. These finite conditions and thresholds prove both vertex validity and edge coverage for all t>=t_min. This completes the seed-family proof.

## 4. Extend the outer parameter m without changing old labels

The B set is {0,g,...,g(n-1)}. At a current edge count q add g new A vertices with labels q+gn-e, 0<=e<g. Their gn differences are exactly [q+1,q+gn], because subtracting all g*i from the consecutive e values gives every residue once. The new labels exceed q, so injectivity and range persist. Repeating this operation constructs every

    m=m0+g*a,              a>=0,

with the same certified k range. Explicitly the added A labels are q0+v*gn-e, 1<=v<=a,0<=e<g, where q0 is the seed edge count.

## 5. The single-stream k-parameter version

periodic_prefix.py uses k itself as the parameter and a stream of length k-E and step n. It is the same theorem after substituting t=k-E, J=1, p=n. High labels nk+c become nt+(nE+c). Its residue complement lists are therefore

    fixed:   r+n*j,          0<=j<u_r;
    high:    nk+r+n*j,       u_r-E<=j<=m0+1.

Starts are delta-c for low C and n(E+1)+c-delta for high C. The implementation verifies these exact identities, affine collisions and bounds, returning a proved k_min.

## Scope and reproducibility

The two certificate checkers perform no search. Native discovery solvers only propose the finite data. The proof above establishes the all-parameter implication independently of those solvers' completeness. Their EXHAUSTED and UNKNOWN results concern only their prescribed label restrictions and are never graph nongracefulness certificates.

verify_periodic_certificates.py checks the learned certificates, their conversion between both parameter conventions, full graphs at multiple parameters, and deliberate corruptions. PROOFS_odd_cycle_even_outer.md gives a short direct proof of the new n=5 formula and a finite-certificate proof of the n=11 family.


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
