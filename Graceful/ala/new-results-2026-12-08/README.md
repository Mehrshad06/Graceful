# New graceful research: 2026-12-08

## Results

- Explicit complete proof for m=k=1, n=4w, t=2, single-cycle core.
- Corrected and proved Amir formula for p*K_(t,t), p odd, n=pt, m=th, arbitrary k.
- Consecutive outer orders for p*C4, every p,m.
- Two new infinite formulas prove Ala(m,C4+C6,m+1) for EVERY m>=1, with two prior finite witnesses handling m=1,2.
- t=1 is already completely classified by Alaeiyan-Kaheni; its consecutive case is not a new result.
- The consecutive-outer theorem for EVERY arbitrary 2-regular core and arbitrary n is NOT proved here. UNKNOWN search outputs are not nongracefulness claims.

## Layout and reproduction

- src/: C++ constructors and heuristic search; separate Python graph verifier and prior-coverage audit.
- build/: locally compiled binaries.
- results/: exact emitted witnesses, fixed random seeds, raw search results and validation counts.
- documents/: Persian proofs and the preserved original Amir message.

Run `build/constructions.exe` for the C++ suite, or `python src/independent_check.py` for the independent checks. To compile: `g++ -O2 -std=c++17 src/constructions.cpp -o build/constructions.exe`.

Readable PDF/HTML reports: Book/Mehrshad/Graceful folders 17,18,19 and Supplement-2026-12-08.pdf. Existing proofs and saved JSON certificates were not overwritten.
