#!/bin/bash
# census.sh TL PAR : core-lemma census.
# For every (n,t), 2 <= t < n <= 16, and every step pair (g,gC) with 1 <= g,gC <= min(t,4),
# (g,gC) != (1,1), run corelemma with a time limit of TL seconds (PAR runs in parallel).
# A solution for (n,t,g,gC) proves (Lemma 3 of the report) that Ala(m,Circ_n(t),k) is
# graceful for every m with g | m and every k with gC | k.
# output: census/<n>_<t>_<g>_<gC>.txt   (last line: "found 1", "found 0" = exhaustive none,
#          "sum condition fails" = impossible, or empty/partial = timeout)
TL=${1:-20}
PAR=${2:-8}
mkdir -p census
rm -f census/*.txt
for n in $(seq 3 16); do
  for t in $(seq 2 $((n-1))); do
    lim=$(( t < 4 ? t : 4 ))
    for g in $(seq 1 $lim); do
      for gc in $(seq 1 $lim); do
        if [ $g -eq 1 ] && [ $gc -eq 1 ]; then continue; fi
        echo "$n $t $g $gc"
      done
    done
  done
done > census_instances.txt
wc -l < census_instances.txt
cat census_instances.txt | xargs -P $PAR -L 1 sh -c 'timeout '$TL' ./corelemma.exe $0 $1 $2 --gc $3 --max 1 > census/$0_$1_$2_$3.txt 2>&1'
echo census done
