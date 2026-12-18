# Cubic-core continuation, 2026-12-11

[Persian main report](../../06_reports/continuation_20261211_t3/t3_progress_20261211.pdf) and [technical appendix](../../06_reports/continuation_20261211_t3/t3_appendix_20261211.pdf).

Complete certification for cubic bipartite cores through side size 13. This phase adds n=12 (56349 classes) and n=13 (481309 classes), and their bipartite complements. Arbitrary unbounded cubic cores remain unproved. Analytic construction and precise symmetry assumptions are explained in the report.

This is the code directory. Parallel research categories contain proofs (01_proofs), witnesses (03_certificates), graphs (04_graphs), verification (05_validation) and reports (06_reports), each under `continuation_20261211_t3`. Tools are local in `tools`.

Run from this directory:

```
./build.ps1
python verify_release.py
python verify_release.py --regenerate
python test_symmetry.py --output-dir work/symmetry
python completion_table.py --output-dir work/tables
```

The verifier automatically detects the research-category layout. Regeneration reruns genbg, searches and independently verifies. Solver budget failures mean UNKNOWN. The symmetry constructor requires explicit action permutations and performs no label search. Its assumptions are validated.

All 54 outer-completion cases are independently regenerated. The 210 construction instances have 1890 independently checked outer-base walks; 2268 additional direct checks validate the three-copy formula. Instances are not claimed to be distinct isomorphism classes. All finite-list source/witness archives are paired and hash checked.

The asymmetric example is class 1665 of the complete n=12 list, with bipartition-preserving group order one; its standalone TSV uses row id one. It is positively certified, not a noncordial graph. For optional rebuilding of find_asymmetric, run tools/build_nauty.ps1 first and then build.ps1.

See [working conventions](../../07_notes/WORKING_CONVENTIONS_fa.md) for the user's persistent organization and writing preferences.
