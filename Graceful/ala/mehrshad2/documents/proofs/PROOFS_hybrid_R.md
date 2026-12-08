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


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
