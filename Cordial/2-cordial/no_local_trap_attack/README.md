# Exact adversarial search for local traps

The universal no-local-trap assertion is **false**. Integer CP-SAT found a 6-regular bipartite connector at n=14 with a balanced 7-by-7 selected submatrix containing 20 edges, target 21, and no improving B, C or simultaneous one-on-each-side swap. A second SAT witness lies on the upper side h=22. Independent direct enumeration checks all 2,499 neighbors in each case.

Read [report_fa.md](report_fa.md) for the full Persian account. The canonical matrix, exact move histograms, neutral lower-potential escape, and cordial witnesses are in `counterexample_certificates.json`.

The final exact model reports 18 UNSAT and 2 SAT cases for distance one, and 20 UNSAT cases for distance two, covering the ten requested (n,t) pairs on both sides. UNSAT means the integer solver completed its search; it is not an unlimited theorem or a separately proof-checked SAT certificate. Timeout histories are retained and explicitly labeled UNKNOWN.

Reproduce in an isolated Python environment:

```
py -m venv .venv
.venv/Scripts/python -m pip install -r requirements.txt
.venv/Scripts/python exact_model.py --profiles --distance 1 --output cp_final_d1.json
.venv/Scripts/python exact_model.py --profiles --distance 2 --output cp_final_d2.json
.venv/Scripts/python check_model.py
py check_reduction.py
py analyze_counterexample.py
py final_check.py
```

The matrix/degree, distance and move checks use exact integers. The graph helpers import unchanged earlier research from sibling folders. The solver uses CPU. The isolated environment, generated caches and console progress are ignored; JSON certificates and code are versioned. The v4 manuscript and prior research are untouched.
