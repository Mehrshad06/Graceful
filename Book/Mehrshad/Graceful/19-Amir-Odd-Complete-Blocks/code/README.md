# Reproduce constructions and checks

Compile: `g++ -O2 -std=c++17 constructions.cpp -o constructions.exe`

- `constructions.exe` runs the complete C++ validation suite.
- `constructions.exe n4w 1` constructs the n=4 example.
- `constructions.exe amir 3 2 1 2` constructs the corrected Amir example.
- `constructions.exe amir-raw 3 1 1 1` reproduces the invalid original formula.
- `constructions.exe c4 3 3` constructs the consecutive-outer p*C4 example.
- `constructions.exe c4c6 9 10` constructs the new infinite-family example.
- `constructions.exe t1 3 4` is only a check of the known matching theorem.
- `python independent_check.py` verifies emitted labels with a separate edge builder.

The formulas are proved for the unbounded parameter ranges in the reports. The explicit edge verifier has a resource limit of 50 million edges; reaching a resource limit has no mathematical implication. Search output UNKNOWN is never a proof of nongracefulness.
