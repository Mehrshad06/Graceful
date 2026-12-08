#!/bin/bash
# portfolio search: try several branch orderings / symmetry settings in parallel
n=$1; T=${2:-600}
for o in uxy uyx xuy xyu yux yxu; do
  ./solvers/crown_wave.exe $n --order $o --nosym --time $T > pf_${n}_${o}_nosym.txt 2>&1 &
  ./solvers/crown_wave.exe $n --order $o --time $T > pf_${n}_${o}_sym.txt 2>&1 &
done
wait
grep -l VERIFIED pf_${n}_*.txt 2>/dev/null | head -3
