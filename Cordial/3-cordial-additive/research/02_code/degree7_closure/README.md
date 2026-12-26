# Degree-seven closure checkpoint

Certified new domains: n=17, actual degrees 7 and 10; n>=27, actual degrees 7 and n-7; supplemental n=16, actual degree 9. Outer sizes m,k are positive integers. Sizes 18..26 remain OPEN. The threshold 27 is certified, not proved minimal. No final PDF was rebuilt.

Code, certificates, validation and proofs occupy separate degree7_closure directories. Prior n16_degree7 files are read-only dependencies. All folder names are English.

## Run

Use Python 3.12 with -B to avoid writing bytecode into frozen dependencies.

    python -B solve.py input.json M K output.json
    python -B verify_bundle.py ../../05_validation/degree7_closure
    python -B functional_e2e.py ../../05_validation/degree7_closure
    python -B integrity.py ../../05_validation/degree7_closure/integrity_result.json

Run these commands from 02_code/degree7_closure. Input JSON has an adjacency array: row i contains the zero-based C neighbors of B vertex i. The solver deliberately rejects sizes outside its certified new domain. It does not implement an unproved unconditional K7 induction.

Full verification compiles the two independent C++ checkers using GCC with OpenMP, re-enumerates all canonical patterns, reads threshold and n17_local certificates and checks all local constructions. The default compiler fallback is C:/msys64/ucrt64/bin/g++.exe; place its bin directory on PATH. The optional --arithmetic-only flag skips exhaustive C++ replays and must not be reported as a fresh full replay.

The independent checker does not import the constructor. It checks the monotonic identities, terminal tables, compressed classes, component obstructions and all stored full graph witnesses using its own direct vertex/edge counter. The separate functional runner invokes installed constructors and independently counts resulting labels, including forced terminal and special paths.

## Data format and coverage

threshold/0.bin..95.bin contain nine-byte local proof records. threshold/0.txt..95.txt contain supplementary single/pair repair chains. One n=27 row uses the structural zero-pair lemma; its uniform tail starts at 28.
n17_local/0.bin..95.bin contain four-byte ternary B words; 0xffffffff denotes a residual handled by terminal17.json.
The n>=27 family count 12,201,605 is shared across the infinite domain, not a fresh enumeration for each n. There are two additional compressed classes, at sizes 28 and 35, with four direct/complement witness inputs.
Terminal tables cover all compatible error vectors and all nine outer bases, in both actual degrees.
The generators directory contains the C++ search sources as provenance. These historical generators use relative scratch directory names and must be run in a separate scratch directory, never in a protected certificate folder. Independent verification does not require rerunning the search.

## Integrity

baseline_hashes.json and protected_all.json preserve the original snapshots. Compare SHA-256 hex case-insensitively. bundle_hashes.json independently protects all published code and certificate data. new_files.json lists the new bundle files. Full reports and exact replay output are in 05_validation/degree7_closure.
