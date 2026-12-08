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


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
