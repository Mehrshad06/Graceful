# All-n cubic constructor

This phase proves all finite simple cubic bipartite cores, n>=3, and all positive outer sizes. See [the full proof](../../01_proofs/continuation_20261212_t3_general/PROOF_t3_all_n_fa.md).

Python standard library only. Run `python reproduce_checks.py --output-dir work/checks` from this folder. Inputs use zero-based adjacency lists, three distinct entries per row and degree three in every column. `cubic_constructor.py input.json output.json` constructs balanced middle labels; `ala_constructor.py input.json m k output.json` completes the Ala graph. Create parent folders for single-file outputs first. `verify_cubic.py` and `verify_ala.py` independently walk edges. Sample graphs are in ../../04_graphs/continuation_20261212_t3_general.

The perfect-matching/cycle condition is essential: arbitrary balanced B labels are not assumed completable. The theorem is not a theorem about multigraph cores or all connected graphs.
