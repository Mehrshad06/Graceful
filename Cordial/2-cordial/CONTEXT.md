# Compact continuation context — 2026-12-14

## User and locations
- User speaks Persian and wants simple step-by-step explanations, explicit binary vertex/edge counts, and the manuscript's counting framework where valid.
- Source directory (read-only research inputs): `C:\0Me\IUST\Graceful\Book\Kiana_Kermanshahian`.
- Main source: `Ala_Graph_elsarticle_clean.pdf` (14 pp), equivalent `paper.tex.txt`; Persian `پروژه.pdf` (73 pp); editor evaluation `Referee/report (1).pdf` (2 pp).
- All primary code, experiments, reports and notes belong under `C:\0Me\IUST\Graceful\Cordial\2-cordial` (this directory). Request scoped write permission if a later turn lacks it.
- Start future work by reading this context; read full proofs only when needed. Do not reread all PDFs by default.

## Definition and manuscript status
H=Ala(m,G,k): independent parts A_m,B_n,C_n,D_k; complete AB and CD; fixed simple t-regular bipartite core G between B,C. Binary vertex labels; edge label absolute difference. Cordial iff both vertex and edge label-count differences <=1.
N=m+2n+k, q=n(m+k+t). Delta means E1−E0. For s_X=#ones−#zeros, Delta_K=−s_A*s_B−s_C*s_D. For b,c one-counts in B,C and h=e(B1,C1), E1(G)=t(b+c)−2h.
Manuscript claims exactly two noncordial families: (i) t odd,n=2 mod4,m,k odd; (ii) t=0 mod4,m,n,k odd. Both obstructions have valid independent proofs (Eulerian q=2 mod4; all-odd-degree N+q=2 mod4). General positive classification for all t remains UNPROVED here.
Original Lemma 3.1/Remark 3.2 prescribe profiles without proving realizability on arbitrary fixed G. Explicit errors: n=t=5 requests 3 zero B vertices when only 2 exist; n/4 fractional in I.2.B; even t cannot give odd Delta_G; “Delta_K always +/-2” false (can6); sign errors. Editor document recommends rejection before peer review. Duplicated conclusion sections not confirmed in current PDF.

## Established results
Adding an opposite-labeled twin pair to A or D preserves cordiality (+1 vertex each label,+n edges each label). For positive sufficiency it is enough to prove outer bases (1,1),(1,2),(2,2), using reflection/transposition for (2,1).
If G itself is cordial, Ala(2,G,2) follows by A=D=(1,0).
Full direct proofs for outer (2,2) were previously obtained for t=0,1,2,n−1,n. t=2 uses even cycle components and explicit label patterns; disconnected cores covered. Historical report: `review_2026-12-14/reports/base22_proof_status_fa.md`.

## NEW: t=3 completely proved for every fixed G, connected or not
Read `proofs/t3/proof_en.md` for the self-contained proof, or `proof_fa.md` for Persian. Algorithm `proofs/t3/scripts/construct_t3.py` implements it without changing G.
Keeps manuscript counts (I.1.1 p4, I.2.A.1 p6, I.2.B.1 p7). Let C1 size floor(n/2), r_i=#C1 neighbors of b_i, w_i=2r_i−3 in {-3,-1,1,3}. For n>3 pick two distinct B neighborhoods and explicitly choose C1 so one r=1, another r=2. Thus weights include -1,+1. Sum w=0 for n even,−3 for n odd.
Selection lemma gives B1 as follows (row n mod4: |B1|, sum w on B1, Delta_G):
0: n/2,0,0; 1: (n+1)/2,−1,−1; 2: n/2−1,0,0; 3: (n+1)/2,−2,+1.
Proof: zero-sum weights decompose into opposite pairs and (3,−1,−1,−1)/(−3,1,1,1) blocks; total−3 leaves −3 or three−1. Reserve real pair(−1,1). Collections with a 2-block allow any even selected length. Odd n has one exceptional all-4-block case; borrow a 4-block and select four from seven of sum−2. Full cases in proof_en.md.
Set A=(1,0) always; D=(1,1) only for n=2 mod4, otherwise (1,0). Every case has n+2 vertices each label. AB,CD each n edges each label. Delta_G=sum_all_w−2sum_B1_w, so |Delta_H|<=1. n=3 coreK33 handled explicitly.
This also proves t=3 for all positive EVEN m,k via twin-pair extension. Does NOT prove all t or other outer parity bases.
All 4 actual neighbor-count types are allowed. Strictly forcing only 1/2 same/opposite profiles is impossible for Fano/Heawood core: 7 nonmonochromatic triples would require14 cross-color point-pairs, but a 7-point coloring has at most12. The counting framework and vertex counts are preserved; the invalid profile restriction is repaired.

## Verification, files and presentation
- t3 result file `proofs/t3/results/verification.json`: 42,298 admissible integer profiles n4..100; all 2065 labeled cubic cores n3..5; 26 distinct legacy core inputs; 300 deterministic switch samples up to n200. Direct independent edge counts all pass. Checks support implementation, not replace proof.
- Earlier `review_2026-12-14/results/audit_results.json`: 76,992 bounded instances, zero discrepancies with claimed classification. NOT a general proof. Legacy output comparison2016 is read-only, not a rerun.
- Existing `legacy/` and original source files have not been edited.
- Inline graph `paper-labeling-explained.html` must be referenced from the thread visualization root with forward slashes; direct C:/0Me reference failed “Invalid visualization read request”. Serving copy lives under `C:/Users/User/.codex/visualizations/2026/12/14/01a273e7-edd2-7753-af95-c615cc048307/`. It illustrates 3 requested zero B vertices versus2 available, not a counterexample to final classification.
- Reload the full visualize skill before creating/updating any visualization. Prefer exact diagrams; do not use generative images for mathematical labels.
