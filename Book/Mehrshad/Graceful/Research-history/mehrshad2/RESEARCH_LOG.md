# Research log after the n=10/n=14 certificate stage

## Moment guidance and exact cycle-merging trades

The two missing n=8 cores were tried with two-stream parity templates,
valid two-exception prefixes, intermediate-slope affine seed lifts, and
three/four-edge label-set trades; no all-outer formula for them resulted.
These are restricted-template failures, not graph-negative proofs.

For the single-stream exceptional-D template, derived the exact necessary
identity 3*S_low=n^2-3n/2+3*L-tau and hence tau=n^2 mod3. This exposed
the wrong low-C choice for n divisible by3. Guided synthesis found full
connected formulas for n=12,16,20 and several disconnected full families.
Low-set optimization also excludes permanent exceptional/stream difference
collisions; the final exact certificate remains mandatory.

Implemented a same-slope three-edge switch preserving the entire affine
difference multiset. Replaying13 moves produced11 new core formulas;
in particular it merged seeds into connected n=24,28,32 with a single move
each. The expanded all-outer catalog now has33 certified cores,13035 full
graph checks and33 rejected corruptions. Forty-four further graph checks
accompany exact replay of every trade. Connected even n=4..34 is now proved
for all positive m,k, verified on784 parameter pairs including1000,997.
R still handles every n=2 mod4 beyond this interval as well.

Persian proof files: PROOFS_FA_moment_guidance.md,
PROOFS_FA_three_edge_core_trades.md, PROOFS_FA_connected_even_through34.md.
RESEARCH_MAP_FA.md records the global coverage and actual unresolved gaps.
No arbitrary-n existence theorem for the normalized construction or for
the availability of a merging trade has been asserted.

## Full-parameter breakthrough after revisiting the search restrictions

Searched all-k certificates with seed m0=1,B step1 for even n, instead of
only growing fixed-k tables or forcing both core label sets to be APs.
Found five complete n=8 core families: (8),(4,4),(2,6),(3,5),(2,3,3).
Each is valid for every positive m,k, including both odd. The connected
C16 formula has D=[9]+[17+8l:0<=l<k-1] and two constant C labels8,11.
A residue-strip partition gives a short direct Persian proof. Two other
new all-m/all-k cores were incidental exact certificates: (6,10),n=16;
(7,13),n=20. new_full_outer_formulas.py freezes seven certificates and
passed2765 full graph checks plus seven rejected corruptions. The basic
dispatcher includes them and its4320 prior-range checks still pass.

For the old R interval template with n=2r, summing all core differences
forces delta=(5r-1)/2; even r is impossible for that template. This explains
why a naive even replication of R cannot solve n divisible by4. The new
exceptional-D template escapes the hypothesis. A moment-normalized trial
for larger n was tested but not promoted to a universal construction;
raw failures and exact positive incidental certificates are retained.
The n=8 cores (2,2,2,2) and (2,2,4) remain outside an all-outer formula.

## Further continuation: two nontrivial outer layers

Found AP-B step1 seeds for every n=7,8,9 core at k=2 and3, and every
n=11,12 core at k=2. A bounded natural-order pass left five n=8/9 cases;
two-second retries and alternate B orders resolved all five. Three n=11,
k=2 cases also resolved on retry. Every positive seed was independently
verified. The frozen small_outer_catalog contains83 positive rows, including
additional partial n=12,k=3 and n=13,k=2 rows, and passed8632 full graphs.
All83 seeds have A0=n(k+3), giving A_j=n(k+3+j) for arbitrary m.

Combining these rows with previous complete small-n results proves every
core for3<=n<=10,min(m,k)<=3 and every core for3<=n<=12,min(m,k)<=2.
The unified basic_proved_formulas dispatcher passed4320 full graph checks,
including outer size1000. Persian proof and an explicit n=7,k=3 example:
PROOFS_FA_two_outer_progress.md. This does not settle larger outer sizes.

Proved template obstructions now prune equal B/C AP steps (2n core edges
have at most2n-1 possible differences), and parity-incompatible AP step
combinations for even n. These are template impossibility theorems, never
graph nongracefulness conclusions. See PROOFS_FA_arithmetic_obstructions.md.

## Further continuation: complete one-outer theorem through n=14

Completed every core partition for n=11,12,13: 14,21,24 certificates.
Initial 0.2-second natural-order searches left seven UNKNOWNs; targeted
two-second retries and alternate B permutations found all seven. The
frozen table now stores B explicitly instead of assuming its natural order.
All 78 table rows passed 15912 complete graph checks. Together with the
previous n=3,4,5,6,10,14 theorems, all 133 core types for 3<=n<=14 now
have explicit formulas for min(m,k)=1 and the other outer size arbitrary.
one_outer_through14.py passed 8246 checks, including outer size1000.
Persian proof: PROOFS_FA_one_outer_through14.md. This is finite-n complete
coverage with unbounded outer size, not a theorem for arbitrary n.

The targeted n=5,k=9 scans with m0=9,11,13 and AP-B steps1/2 did not
yield new seeds in their allotted times. Those outputs are retained in
remaining_frontier_outer9.json, with no graph-negative interpretation.

## 2026-11-15: actual PySR execution and additional proved ranges

PySR 2.7.2 and Julia 1.11.9 were installed locally. The actual 504-row
control fit completed. Low-loss floating polynomial proposals, followed
by rational reconstruction (denominator <=64, coefficient error <=1e-6)
and an exact symbolic identity, recovered C_i=n(k+3)/2-i on R's middle
branch. Forty-five complete held-out graphs also passed. This is recovery
of a known proved family, not a new universal gracefulness theorem.
See PYSR_RESULT_FA.md and results/pysr_exact_control_certificate.json.

Windows temp paths containing # broke Julia's file-URL self-test; relocating
temp fixed it. Uncached PythonCall loading produced a diagnosed world-age
failure; standard cached loading passed conversion. Julia's optional REPL
precompile workload stalled opening a fake PTY in the sandbox. Only that
local workload was guarded, with backup and repair_pysr_runtime.py; the
SymbolicRegression algorithm was unchanged. All attempted setup logs remain.

New independent formula theorems: both n=5 cores now cover min(m,k)<=8,
and every core for n=7,8,9 covers min(m,k)=1. Their Persian proof tables and
search-free constructors passed 3872 and 3876 full graph checks. The fixed
outer catalog now contains 36 seeds (1944 checks). These theorems came from
exact seed search and the outer-extension lemma, not the PySR control.

A 578-case parity-stratified coverage manifest distinguishes proved-formula
coverage from unresolved cases; no UNKNOWN was labeled nongraceful. The
affine proof gate now rejects noninteger data and out-of-domain requests;
531 positive graph controls still pass and six malformed requests fail.

## Subsequent periodic continuation: progress; full goal still incomplete

Proved a new connected-core family at n=5 and n=11: every positive m,k with an even outer size, plus the previously known one-outer-vertex cases. The fixed seed data and direct proofs are in odd_cycle_even_outer.py and PROOFS_odd_cycle_even_outer.md. The n=5 m0=2 seed has A=[5k+20,5k+19], B=[0,4,8,2,6], C=[5k+3,5k+10,5,5k+9,5k+6], D=[1]+[11+5l:0<=l<k-1], valid k>=2. Two new A vertices q+10,q+9 extend m by two. k=1 is supplied by connected_one_outer; layer reversal gives k even. The n=11 seed is stored explicitly, not rediscovered at runtime. Both-odd outer sizes greater than one and the disconnected n=5 core (2,3) remain unresolved.

Implemented and proved a general finite residue-strip certificate in periodic_prefix.py and periodic_multi.py / PROOFS_periodic_certificates.md. The latter has k=E+Jt, J D streams of step p=Jn, affine A,C and exceptional D slopes 0 or p, explicit residue-strip complements, exact multiset identities for nonstream edges, and affine vertex-collision/range checks. The prefix version uses k directly. Exceptional D can be either constant or affine, and A need not be fixed to q. verify_periodic_certificates.py validates known n=3 controls and the new n=5/n=11 families, conversion between the parameter conventions, 80 parameter graphs, 12 deliberate corruptions, and 1,408 full construction/dispatch graphs. All passed; unsupported cases are reported as unproved, never nongraceful.

Discovery searches and exact bounded failures are saved in results: n5_prefix_synthesis.json, n5_prefix_batch_synthesis.json, n5_free_A_synthesis.json, n5_odd_multi_synthesis.json, n5_odd_free_A_synthesis.json, n5_three_exceptions_synthesis.json, n5_odd_multi_g4_synthesis.json, n5_even_prefix_synthesis.json, n5_high_exception_synthesis.json, and n5_mixed_exceptions_synthesis.json. Compressed raw JSONL outputs and parameter inputs accompany batch searches. These test restricted label families, not the original graph existence problem. Increasing the tested constant ranges alone is not a universal proof.

The fixed-B exact witness at n=5,m=1,k=3 is A=[30], B=[0,2,4,6,8], C=[16,29,25,24,1], D=[26,10,12]. It demonstrates that a restricted periodic template failure does not rule out even a fixed-B labeling. Controls and the n=19 five-second UNKNOWN follow-up are saved in results/periodic_research_controls.json. A free-A discovery batch initially exceeded the solver's caller-side label bounds and crashed; make_free_A_prefix_batch.py now rejects out-of-range labels before indexing, and the deterministic batch was rerun. The failure is recorded in results/free_A_initial_run_failure.txt; no accepted certificate uses the aborted run.

Parity insight for a possible future odd-outer construction: with n=5,m=1,k=2t+1, B all even and A parity a, let c be the number of odd C and d the number of odd D. The odd-edge count forces 5(a+d)+(2t+3-2d)c=5t+10. For mixed C parity, c=2 requires d=t+4-5a, while c=3 requires d=t-1+5a; c=1 or4 is impossible. Thus one exceptional D plus balanced parity streams forces uniform C parity, whereas three all-even exceptions can permit mixed C. These restrictions guided the saved searches; they are template restrictions, not graph obstructions.

Next substantive work: either construct a broader two-parameter family for the still-unproved odd/odd outer sizes, or find an invariant-preserving insertion/gluing theorem for arbitrary core partitions. Purely accumulating fixed-n samples does not discharge the full objective. A generator for a search-free construction of arbitrary-sized core templates is still missing.

## 2026-11-14 continuation: progress; full goal remains active and unproved

Completed the missing proof PROOFS_uniform_odd_splitting.md for the existing additive-generator construction. It has a direct seven-case residual verification and an explicit four-admissible-map realization of (0,2) for every odd s>=21. Reordered the selected transpositions by conjugation exponent: their edge graph is a forest, so any product order has the same required cycle lengths. Telescoping the shifts gives L<=s+2(s-number_of_parts)<=3s-2, replacing the earlier quadratic bound. The construction now uses much smaller R seeds: the s=21, partition (10,11) example dropped from r=386 to r=62. The independent verifier made 252 product checks and six full-graph checks; full compressed witnesses and both old/new verification reports are retained. The block arrangement is adapted from Donovan-Grannell (2017), https://oro.open.ac.uk/49513/1/additiveperms.pdf; the finite specialized completions and new group/splitting arguments are explicitly verified in our proof.

New theorem: **all four n=6 core types and every positive m,k are graceful**. The former fixed-R exception (3,3) has the formula A_j=6(k+3+j), B=[0,2,4,1,3,5], C=[3k+7,6k+12,6k+10,3k+6,3k+5,6k+14], D_l=7+3l. Its residue-three proof is PROOFS_n6_all_cores.md; n6_all_cores.py passed 14,000 independent checks and verifies alpha/gap eligibility. The other three partitions retain their R certificates. scan_two_C6_AP.py preserves the bounded discovery searches; a k=7 witness exposed a pattern then proved for every k, including even k.

The two-C6 formula led to a second normalized problem for every odd r: low C=rk+(3r+1)/2+u, high C=2rk+3r+1+2u, usual R B,D,A. Exact low/high target sets with boundary holes are in PROOFS_hybrid_R.md. The r=3 complete scan has (6),(3,3),(2,4), omitting (2,2,2) even though old R covers that graph. The r=5 scan completed and covers all 12 partitions. The bounded r=7 scan produced 32 partitions. There are 47 verified parameter-uniform certificates and 1,128 full-graph checks; no all-r existence claim is made.

edge_path_padding.py now permits two insertion cuts in B and each C color. One-edge replacement by a 9-edge path then gave 37 valid component extensions among 40 inspected n=6/n=10 seed/component cases, where contiguous single-block insertion gave none. Independent normalization/topology/full-graph checks (111 graphs) are saved. The conditional lemma is PROOFS_edge_path_padding.md. A stable universally extendible certificate class is still missing; the three restricted failures are not graph negatives.

PROOFS_parity_necessary_test.md proves that every admissible Ala passes the standard odd-edge cut/capacity condition, and the Eulerian edge-count congruence. parity_cut.py checked 8,512 instances. This prevents a superficial parity argument from being sold as a nongracefulness classification. PROOF_nonalpha_block_scaling_obstruction.md separately proves delta=(s-1)/4 for one specified scaling of the non-alpha n=4 seed; that is only a template obstruction.

The next unresolved small target is n=5, especially arbitrary outer parameters. make_fixed_AP_B_exact.py and make_periodic_AP_D_exact.py generate restricted exact solvers. scan_n5_periodic.py searched arithmetic B steps 1..4, outer seeds m0<=step, D=delta+5l, C always below the first D or above the last, at discovery k=20 with bounded per-call time. It sought a stronger algebraic certificate by residue strips; no certificate was found in these restrictions. This does not decide any graph. A control call at n=3,m=1,k=20,B=[0,2,4],delta=7 reproduced the known formula witness, validating the intended restriction wiring.

Useful next broadening: allow a fixed exceptional prefix of D labels plus an AP of length k-E. The known n=3,m0=2 formula needs exactly such an exception. For C slopes 0 or n, the AP starts are delta-c (low C) and n(E+1)+c-delta (high C). In each residue r0=1..n, writing start=r0+n*t, the non-AP edge labels must be the fixed values r0+n*j for 0<=j<t and the affine values nk+r0+n*j for t-E<=j<=m0+1. This is a finite all-k certificate, provided vertex injectivity/sign/range conditions are proved. It has not been implemented or established for n=5.

Additional possible route: a mixed-radix extension of S. For even n and an odd divisor p, define tau_p(j)=2p*floor(j/p)+(j mod p). If a core pair satisfies tau_p(gamma)-beta=[(1-n-p)/2,(3n-p-1)/2], set X=kn+(n+p+1)/2, C=X+tau_p(gamma), D=X-1-e*p-2n*l for e=0,1 and 0<=l<k/2, and A_j=(k+3+j)n. Then the usual interval proof gives every even k and all m. p=1 is the old S core pair; p=3 yields a pair for two C6 at n=6. General core-pair existence is still unknown. The full all-m,k two-C6 theorem above is stronger for that one graph.

## New symbolic synthesis: the connected one-outer-vertex case is complete

### Subsequent complete n=3 and n=4 results

PROOFS_n3_all_outer.md proves every positive m,k at n=3, the only core C6. n3_all_outer.py implements both m-parity formulas and passed 10,800 independent graph checks. B=[0,2,4]. For the odd-m seed m=1, C=[1,3k+8,3k+6], D=[7+3l:0<=l<k]. For the even-m seed m=2, C=[3k+5,3k+6,1], D=[3]+[7+3l:0<=l<k-1]. AB base labels are [3k+9] and [3k+12,3k+11]. Each added A pair receives q+6,q+5, filling exactly the next six edge differences. The proof covers k=1 empty-progressions explicitly.

This also yielded an alpha-free one-sided extension lemma: B={0,g,...,g(n-1)} permits g new A vertices q+gn-e, 0<=e<g. No old label changes; all new labels exceed q. It does not assert such seeds always exist.

PROOFS_n4_all_cores.md proves every positive m,k for BOTH possible n=4 cores. n4_all_cores.py passed 9,600 independent checks. Both have A_j=4(k+3+j), D_l=5+4l. Connected core uses B=[0,1,2,3], C=[4k+8,4,4k+3,4k+9]. Two C4 components use canonical B=[0,2,1,3], C=[4k+7,4,4k+4,4k+9]. Residue lists modulo four give a direct proof for all parameters.

Discovery files AP_D_cover.cpp and two_C4_AP_cover.cpp search only AP D sets with fixed B label sets; results/AP_D_scan.json and two_C4_AP_other_pairings.json preserve witnesses and restricted failures. AP_D_cover.cpp is intended for k>=2; its generated two_C4 variant explicitly bounds the step loop and handles k=1. The xor pairing 2 was necessary to expose the all-k two-C4 formula. fixed_B_exact.cpp found n=3 with B=[0,1,2] exhausted for k=5..20 under its A=q restriction, but these are template failures, not graph results. AP2_B_exact.cpp immediately exposed the valid B=[0,2,4] seed patterns for all inspected k, then the formulas above were proved analytically. No negative graph classification is inferred from those searches.

Current unresolved scope: arbitrary n beyond the established fixed-n tables/families, every cycle partition, arbitrary m,k>1. The full goal remains active and unsolved.

The full arbitrary-core/arbitrary-m,k goal remains active and unsolved. The new theorem in PROOFS_connected_one_outer.md proves Ala(m,C_(2n),1) graceful for every n>=3,m>=1; layer reversal yields every Ala(1,C_(2n),k). connected_one_outer.py contains the explicit odd/even formulas and performed 4,980 independent whole-graph checks with no failures. Unlike prior even-n families, this includes all odd n. The proof is a direct disjoint difference-interval calculation, not an extrapolation of those checks.

Discovery proceeded through two_run_macro.py (D between two C runs), giving a new n divisible by four,k=1 formula, retained in one_outer_vertex.py and PROOFS_one_outer_vertex.md (1,212 checks). consecutive_B_cover.cpp then found fixed odd-n witnesses via exact cover; bounded unknowns at n>=15 were never treated as negative results. two_segment_cover.py found almost no infinite structure. three_segment_symbolic.cpp instead enumerated 2,903,040 interval/sign systems and solved exact linear identities for three descending C index segments plus c_0. It skipped 106,846 rank-deficient systems. Fifteen families were saved in results/three_segment_symbolic.json; rows 0 and 11 yielded the complete even/odd theorem. In the chosen formulas the middle segment has one vertex, making the final expressions short. The symbolic search is not exhaustive over rank-deficient or other labeling templates.

## Edge-dependent odd lifts and complete fixed-factor catalogs

PROOFS_odd_cycle_lifts.md records the full proof with vertex-injectivity checks. Choosing independent admissible permutations on base edges allows actual cycle lengthening. A base cycle of half-length r with shift voltage V yields gcd(s,V) cycles of half-length rs/gcd(s,V). General monodromy gives r times its permutation-cycle lengths. Every partition of 7 and of 9 has an explicit four-admissible-permutation witness in the complete finite catalogs. verify_lift_catalogues.py validates these algebraic identities without searching. This proves arbitrary eligible base lengths and outer parameters for these two fixed factors, not a universal split theorem for all odd s. Saved validation counts: 362 shift lifts, 775 seven-fold graph checks, and independent catalog checks of 210 plus 420 graphs. The general even-factor edgewise-consecutive-block template has a sum-mod-s obstruction, which is not a nongracefulness obstruction.

Next useful problem: extend the newly proved connected k=1 formulas to arbitrary k, or find a cycle insertion/gluing rule for arbitrary component partitions. The new formulas generally fail the alpha premise, so existing alpha lifts cannot simply be applied to them.

Date: 2026-11-12. Prior goal turn: progress (new verified formulas, proofs and certificates were written). Current turn: progress; the full arbitrary-n objective is still unproved.

## Productive results

- Heterogeneous odd replication was proved: the seed cores can be different as long as they have identical layer-label sets, common outer labels, the alpha orientation, maximum in A and C-B gap at least two. This strengthens the earlier homogeneous replication result.
- The R construction at auxiliary n=2 is valid directly, although n=2 is excluded by the original t<n definition. Replicating an odd number s>=3 of these auxiliary seeds gives an admissible n=2s graph and an explicit formula for s disjoint C4 components, for all m,k. The proof uses the auxiliary graph only as a building block; it does not change the target's parameter domain.
- A general two-sided extension lemma was proved. A seed with B an arithmetic progression of step g, C one of step h, and the specified alpha/outer ordering extends to all m=m0+ga,k=k0+hb by explicit formulas. This is conditional; no universal seed-existence claim was made.

## Examined induction/trade routes, with saved outputs

1. elementary_trades.py: enumerated two-low/two-high 4-edge trades on the standard R cycle for n=6,10,14,18,22,26. Each trade preserves both color groups' difference multisets. Some split the original cycle, but the obtainable partitions vary with n. Results: results/R_four_edge_trades.json. This did not establish a general cycle-splitting theorem.
2. padding_search.py: tried inserting four consecutive B labels and two consecutive C labels per color, with a common C cut, while retaining every old edge and adding only a disjoint four-by-four core gadget. No gadget for the standard R seed at n=6,10,...,50. Results: padding_consecutive_insertions.json.
3. padding_colors.py: allowed independent cuts in the two C colors for the same insertion model. No gadget on the same parameter list. Results: padding_independent_color_insertions.json. These are finite failures of these very restricted insertion models; they do not rule out other induction operations or graceful labelings.
4. make_alpha_solver.py / alpha_exact.cpp: added threshold constraints to the exact search, forcing A=q and a selected B vertex to zero. For the small equal-component cores inspected, fixing B_0=0 is justified by B-transitivity. The solver is not a general negative certificate when different component lengths are present without looping over zero-orbits. The scan found and independently checked alpha seeds for C4+C4, C8, C6+C6, and C6 at m=k=1. Results: alpha_seed_scan.json.

## Useful seed examples from the alpha scan

For G=2C4, m=k=1, n=4:

    A=[16], B=[0,2,4,5], C=[15,10,11,7], D=[6].

The C-B gap is two. This seed has a non-consecutive B set, so the simple m-extension by one does not apply. It can still be used in the conditional replication lemma for fixed outer parameters. Finding one seed does not prove the family for every m,k.

## Literature check

The single-cycle case Ala(1,C_(2n),1) is the pseudo-double wheel (also described as an angle graph of a wheel). The definition is supported by the authors' manuscript https://www2.cs.arizona.edu/~kobourov/quads21.pdf, Figure 13 and accompanying definition. That source concerns area-universal drawings, not graceful-labeling formulas, so none of its drawing theorems were imported into the proof. Searches under this alternate name did not produce a primary graceful-labeling theorem; this is not a claim of literature exhaustiveness.

## Next work that would move the actual goal

- Seek an insertion or gluing rule that can lengthen a prescribed cycle while preserving a provable difference partition, not just an equal-copy rule.
- Find a family covering n odd and arbitrary outer parameters, and even numbers of C4 components with both outer layers odd.
- The normalized R problem from PROOFS_R_trades.md remains a useful target; r=5 and7 are proved by complete finite core tables, but r>=9 is not proved universally.
- The arithmetic-seed extension lemma can reduce outer parameters to residue classes only after seed existence and explicit seed formulas have been established; it must not be advertised as a solution by itself.

## 2026-11-14: larger odd n, fixed-size frontier, affine boundary synthesis

Recovered and froze the prior positive discovery data. The independent
periodic catalog now has 37 exact certificates. Connected odd n=19,23,27
were newly obtained, with m even and k>=2; the known one-outer formulas
handle k=1, and component reversal handles k even. The general n theorem
is still open; in particular no connected n=21 claim was obtained here.

Freed A labels, varied B step, varied seed outer size, tried exceptional
prefixes with different counts/slopes, and separated odd/even k with two
AP streams. Most proposals failed within their restricted templates.
The decisive small-n progress came from allowing seed m0=3 and from
allowing the maximum label to occur on C, not forcing it onto A.

Fixed-outer catalog: 34 verified seeds; 1836 independent full graph checks.
The finite table and one-sided block-extension lemma prove both n=5 core
types for min(m,k)<=6, with the connected core extending to min<=8.
The exact 14 base certificates and complete AB/core/CD difference lists
are in PROOFS_n5_frontier.md. n5_frontier_formulas.py passed 3388 checks,
including other outer size 1000. The C4+C6,k=5,m arbitrary construction
has an especially short direct proof in PROOFS_n5_fixed_outer5.md.

The periodic finite-certificate theorem underlies the 37-row explicit
formula report PROVED_PERIODIC_FORMULAS_FA.md. There were 23265 full graph
checks and 37 deliberately corrupted certificates rejected. The correct
layer reversal for a union of cycles reverses indices in EACH component;
the old global cyclic reverse is used only for a connected core.

New method: arbitrary affine labels plus same-step AP streams. Split the
parameter modulo the stream step, split each absolute-difference stream at
the affine crossing index, and prove the exact signed endpoint identity
(1-x^s)sum(edge monomials)=sum_i(x^i-x^(q+i)). Separate exact affine bounds
and vertex/stream collision tests prove gracefulness on entire parameter
residue classes. See PROOFS_affine_strip_certificate.md and implementation.
Controls include intermediate C slopes and a stream crossing C, plus a
corrupted formula. 283 full graph checks passed.

Affine lift discovery matches endpoint constants first, then solves for
integer slopes; ambiguous matches use binary assignments. It recovered
the known two-C6 and connected n=5 one-outer families with 14 and 12
variables (248 further graph checks). 667 seed/AP decompositions were
tried with B fixed, and again with B free; no new infinite lift resulted.
Trying 3104 eventual stream geometries pruned 3095 by exact constant
incompatibility before slope optimization. These template failures do not
prove graph nongracefulness. A two-point fit of k=5 and7 was rejected;
its k=9 edge set is already wrong, besides its overflowing vertex bound.

Implementation audit: the first experimental custom fixed-A binary did
not increment the initial DFS assigned-count after pinning A. Its negative
outputs were invalid and were discarded. The corrected binary is named
custom_outer_batch_v2.exe; results/custom_outer_n5_seeds.json is its
independently verified output. Retain the old binary under an explicit
invalid-count name only as a failed implementation record. No theorem or
negative classification uses its outputs.

Next concrete mathematical frontier: connected n=5 both outer sizes odd
and >=9; disconnected n=5 full coverage at outer size 7 and above;
universal lengthening/gluing rules for arbitrary core partitions. Continue
to distinguish absence of a formula, solver UNKNOWN, restricted-template
infeasibility, and an actual nongracefulness proof. No actual negative
family is proved. All original project files remain untouched.


---
مسیر اجرای کدها و داده‌های این سند: `C:\0Me\IUST\Graceful\Graceful\ala\mehrshad2`؛ مسیرهای دادهٔ قدیمی نسبت به این پوشه‌اند.
