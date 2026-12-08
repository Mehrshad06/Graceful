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


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
