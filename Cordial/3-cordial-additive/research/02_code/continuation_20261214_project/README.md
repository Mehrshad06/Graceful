# Integrated project and complement-cubic construction, 2026-12-14

`complement_cubic.py` constructs full Ala labels for t=n-3, all n>=4 and positive outer sizes. It imports the all-n cubic constructor from the adjacent continuation_20261212_t3_general folder. `complement_tails.json` is the fixed normal-form completion table. `verify_regular_ala.py` independently walks any regular Ala graph. `test_complement_cubic.py --output result.json` repeats 1635 direct checks through n=60. Only Python's standard library is needed.

`degree_status.py n --t t` distinguishes proved parameter ranges from unresolved ones; it never interprets unknown as a negative graph. `probe_generalization.py input.g6 output.json` reproduces the failure of one fixed-B generalization. The saved t=4 example has a positive witness; it is not a noncordial graph.

All input-source syntax checks, original-file inventory and certificate reports are in ../../05_validation/continuation_20261214_project. Proofs are in ../../01_proofs/continuation_20261214_project; current PDFs and self-contained HTML in ../../06_reports/continuation_20261214_project. The published report builder is in that source subfolder and accepts ALA_REPORT_OUTPUT and, if the bundled runtime changes, CODEX_NODE_MODULES.
