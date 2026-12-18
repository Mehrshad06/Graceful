# Quartic conditional theorem and algorithm registry - 2026-12-15

This release DOES NOT prove every quartic core or every degree. Known unconditional infinite degrees remain 1,2,3,n-3,n-2,n-1,n. All cores through n=10 retain their earlier finite certification. The new quartic profile theorem is conditional, with a proof for every n under its explicit hypotheses.

`construct_ala.py` dispatches the proved-family constructions and independently verifies YES outputs. `exact_ala.py` is a complete finite decision algorithm for every valid t, not an infinite positive theorem. A budget interruption is UNKNOWN. An exhausted profile search rejects only that sufficient premise, never the graph.

Python standard library suffices for computational code. Compile the bundled C++17 bridge with `g++ -std=c++17 -O2 family_bridge.cpp -o family_bridge.exe`. Dependencies are frozen copies of the authoritative earlier constructors, with their original proofs still in the earlier dated proof folders. The executable is a convenience; its source is included.

Input JSON: `{"adjacency": [[0,1],[0,1]]}` (zero-based C indices, one row for each B vertex). Run `python construct_ala.py input.json 2 3 output.json`. Options: `--profile-budget 5000`; `--exact-budget 100000`; `--exact-budget -1` for unlimited exact fallback. No network service or solver required. See the Persian algorithm document for correctness and complexity.

Reproduce checks with `python validate_release.py` and `python test_dispatch.py`. These write local JSON check reports. The projective-plane graph is an obstruction to the profile premise, not a noncordial graph; a separately verified positive witness is included among the certificates.
