# Project audit and degree-four proof

The Persian report is report_fa.md. Page numbers refer to the 73-page project PDF, with the cover counted as page 1. The original source documents and final manuscript were read without modification.

The complete new degree-four proof is in proof_t4_en.md and proof_t4_fa.md. This resolves t=4 for every fixed simple regular bipartite connector and all positive outer sizes. It does not automatically resolve the complementary degree n-4 or every intermediate degree.

Run the independent verification scripts from this folder.

~~~
py -X utf8 verify_counterexamples.py
py -X utf8 verify_t4.py
py -X utf8 verify_general_and_search.py
~~~

Python 3 and NetworkX are required for verify_t4.py. The other two verification scripts use the Python standard library. The extraction and rendering helpers additionally require pypdf, Pillow and pdftoppm.

counterexamples.json retains exact adjacency lists and algebraic certificates. t4_verification.json records the construction checks. general_search_results.json retains the bounded DP samples. These are final research certificates, not compiler or execution logs.

The graph and dynamic-programming workloads run on CPU. Their small branching state spaces do not have a meaningful GPU implementation in these scripts.

Raw extracted document text, rendered images, exploration files, logs and Python caches are ignored by Git. No copies of the input PDFs are included in the repository changes. Other pending research work in the parent repository is outside this audit's commit.
