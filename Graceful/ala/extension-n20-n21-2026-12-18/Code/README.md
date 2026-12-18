# Reproduce the exact constructions

The expanded catalog contains 1218 fixed core certificates. Prior C6 and 2*C6 formulas are kept separately. Every VERIFIED output is checked against all vertex and edge conditions.

Build from Code/:
```
g++ -O2 -std=c++17 src/graceful_catalog.cpp -o build/graceful_catalog.exe
```

PowerShell examples from Code/:
```
.\build\graceful_catalog.exe --test
.\build\graceful_catalog.exe --construct 3 4 2,2,2,2,2,2,2,2,2,3
.\build\graceful_catalog.exe --construct 5 6 2,2,2,2,2,2,2,2,2,3
.\build\graceful_catalog.exe --construct 3 4 4,4,6,6
```

From package root: `python Verification/verify_extension.py` independently checks all certificates, graph construction, formula comparisons and common consecutive-order coverage.

For even n<=20 the formulas require an even outer order. For odd n from 5 through 21, an even outer order e>=4 and the other order >=e-1 suffice. Prior n=3 and core [3,3] retain their larger domains. The common consequence is every 2<=n<=21 core with k=m+1, m>=3. UNSUPPORTED never means nongraceful.

Search code core_templates.cpp and raw discovery logs are included for provenance. Search is not performed when constructing a labeling.
